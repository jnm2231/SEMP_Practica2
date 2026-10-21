**1.Configuración interrupción a 200 Hz**

Reloj: Queremos que el acelerómetro muestrée a 200Hz -> Una muestra cada 5ms.

Timer: Elegimos el TIM10, que tiene una frecuencia de 96MHz con el prescaler a /1 (reloj APB2, página 39 manual stm32f411, ver frecuencia de reloj en el .ioc, clock configuration).
Configuramos el TIM10 en el .ioc activandolo en MX (Timers -> TIM10 -> Activate), y configuramos los valores del ARR (Counter Period) y el Prescaler.

	Explicación del timer:
	El timer recibe un reloj, en este caso el reloj del bus APB2, que es de 96MHz. 
	
	-**Prescaler**: El parámetro de prescaler determina cada cuantos pulsos de reloj va aumentar en uno el contador. El prescaler tiene 16 bits, por lo que su valor máximo es de 65535.
	Elegimos un valor de prescaler que nos facilite la cuenta para llegar a 5ms, por ejemplo 0,1ms.
	
		0,1ms = Prescaler/96MHz -> Prescaler = 96MHz * 0,1ms = 9600 -> Configuramos en ioc prescaler a 9599 (se pone 9599 porque el hardwer divide por Prescaler + 1).
		
		Si por ejemplo intentamos elegir otro prescaler que de otro tiempo de cuenta, por ejemplo 1ms, nos daría:
		Prescaler = 96 * 1ms = 96000, y tendríamos que poner en precaler 95999, que se pasa del valor máximo 65535, por lo que no podríamos. Escogemos por tanto 0,1ms por que es el valor
		mas redondo que cabe en el prescaler y que nos facilita la cuenta.
	
	-**Counter Period (ARR)**: Tenemos que el timer cuenta cada 0,1ms, y debemos de generar una interrupción cada 5ms. El counter period determina cuantas cuentas debe haber hasta que haya 
	una interrupción. Osea queremos un cpounter period de 50 (50*0,1ms = 5ms). Ponemos en ARR 49 (cuenta desde el 0). 

Activamos en NVIC Settings en .ioc TIM1 update interrupt and TIM10 global interrupt para que la CPU atienda la interrupción de TIM10.

Primera implementación en el código del TIM10: Configuraremos el TIM10 para que cada vez que haga una interrupción imprima algo por pantalla.

Para ello usamos las funciones 

	HAL_TIM_Base_Start_IT(&htim10): Pone en marcha el tim10, pasandole como parámetro la dirección de htim10, que es la estructura creada por el cube MX para represemtar el TIM10.
	
	HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim): Esta función viene definida en Drivers → STM32F4xx_HAL_Driver → Src → stm32f4xx_hal_tim.c. Cuando se ejecuta una interrupcion
	del TIM10, automáticamente se llama a esta función. Viene definida como __weak, lo que significa que si nosotros escribimos otra con el mismo nombre y la misma firma, el enlazador usa 
	nuestra versión. Por tanto, definimos en el main esa función y metemos dentro lo que queremos que se haga cuando se ejecuta la interrupción.
	
**2.Máquina de Estados**

Para implementar el funcionamiento de la cerradura, hemos implementado una máquina de estados con los siguientes tres estados:

	-OPEN: Cerradura abierta
	-CLOSED: Cerradura cerrada
	-BLOCKED: Cerradura bloqueada
	
Se pasa del estado OPEN a CLOSED y viceversa cada vez que se detecta una clave válida en el NFC. Si en cualquiera de los dos escenarios se detecta manipulación (se supera el umbral TH_MAX)
se pasa al estado BLOCKED, de donde solo se puede salir cuando se aprieta el botón de usuario. Usaremos los flags validNFC_flag, shake_flag y button_flag que se pondrán a 1 cada vez que se
cumpla un evento y servirán para indicar a la máquina de estados cuando cambiar de estado.

**3. Acelerómetro**

Para tomar las muestras del acelerómetro, haremos que cada vez que el TIM10 genere una interrupción, ponga el sample_flag a 1 y se tome la muestra en el main. No hacemos que se tome en la 
interrupción para ejecutar el mínimo código posible ahí.

PROBLEMA: La primera vez que ejecuté el programa con la inicialización del accelerometro, se estaba quedando bloqueado en error handler porque al parecer la linea I2C1 SSA (GPIOB PIN 9)
estaba a 0 por algún motivo, devolviendo la función de inicializacion del acelerometro HAL Busy, y no realizaba la inicializacion. Parece que algo bloqueo el bus y este se quedó bloqueado.
Con una función liberé ese bus y funcionó. Luego quité la función y ya el bus quedó liberado y se pudo seguir ejecutando sin la función. 

	**3.1. Restar componente gravitacional**
	Para estimar la componente gravitacional, vamos a usar la ventana de 200 muestras para estimar una media  del valor de la gravedad en cada componente y restarselo a cada componente a la
	hora de calcular el módulo.

**4. Interrupción del botón**

Primero abrimos el CubeMX y configuramos el botón de usuario (PA0) como External Interrupt Mode with Rising edge trigger detection y activamos la interrupción System Core -> NVIC en EXTI 
line0 interrupt.
	