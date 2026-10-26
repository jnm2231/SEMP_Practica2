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
line0 interrupt. En el código, creamos la función HAL_GPIO_EXTI_Callback, donde definimos lo que se va a ejecutar cada vez que se ejecute la interrupción del botón. Para nuestro caso, hemos
realizado primero una comprobación para ver que el pin que activa la interrupción es efectivamente el pin del botón, y dentro introducimos una pequeña comprobación que se asegura de que no
se ha apretado el botón en los ultimos 50ms, para evitar el jitter electrico producido por apretar el botón. Si la comprobación se cumple, se pone el button_flag a 1 para indicar a la maquina
de estados que salga del estado blocked.

**5. Conexión con MRFC522**

Según el manual, el MRFC522 nos permite establecer una conexión con el microcontrolador por SPI, I2C o UART. Elegimos SPI porque el módulo MRFC522 ya viene preparado para usarlo. En la comunicación
SPI el STM32 acuatrá como maestro (evidentemente) generando las señales de reloj e iniciando las transacciones y el MRFC522 responderá cuando se le indique. La STM32 tiene varios canales SPI que 
podemos seleccionar. Nosotros elegiremos el SPI1 por conveniencia. Para establecer la comunicación entre el maestro y el esclavo, usaremos las cuatro señales características de SPI, que se corresponden 
con los pines:
	SCK (PA5): Reloj que sincroniza los bits
	MOSI (PA7): Datos del maestro al esclavo
	MISO (PA6): Datos del esclavo al maestro
	SDA (PA4): Selección del esclavo (NSS/CS). Se corresponde con el pin SDA en el MRFC522. 
	RST (PA3)
	
El módulo MRFC522 tiene además otro pin RST, que reinicia el reloj con una señal de nivel bajo. Podemos configurar cualquier pin GPIO para que se encarge de generar esta señal. 
Elegimos por ejemplo el pin PA3, que configuraremos en el ioc como GPIO Output para poder controlar por SW la señal reset. En el PA4 también lo configuraremos como GPIO_Output.

Hay una cuestión a resaltar. En la linea SPI, la placa STM32 tiene también un giroscopio conectado. Podemos conectar otro dispositivo a la línea, pero debemos mantener el giroscopio deseleccionado. Para
ello, debemos usar la funcion de HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_SET). Lo que estamos haciendo con esta función es poner el pin PE3 a nivel alto. El CS del giroscopio llega por esta linea,
y es activo a nivel bajo, por lo que poniendolo a 1 como hacemos con la función, nos aseguramos de mantener el giroscopio deseleccionadoen la comunicación SPI. Si no hacemos esto, ambos dispositivos podrían
responder a la vez por el mismo bus.

Ahora, en el MX, configuramos en SPI1 como Full-Duplex Master, lo que permite que se pueda transmitir y recibir por MOSI y por MISO de forma simulatánea. Dejamos el resto de opciones como están y solo cambiamos
el prescaler. El SPI1 tiene el reloj del bus APB2 (96MHz) y eligiendo un prescaler de 32, estamos determinando que la frecuencia del reloj SRCK será de 96MHz/32 = 3MHz. Elegimos 3MHz porque la frecuencia maxima 
que admite la interfaz SPI es de 10 Mbit/s, y es mas sencillo depurar con 3MHz que con 6MHz, por ejemplo.

Para probar que la conexión se ha realizado correctamente, realizaremos primero una petición al MRFC522 para que nos indique que versión tiene. Leeremos esta info en el registro VersionReg. Según el manual del 
módulo, esta versión se encuentra en la dirección 0x37, y podemos esperar de resultado 0x91 o 0x92. Por lo tanto, la primera prueba que realizaremos será pedir por SPI al módulo que nos diga su version, y si nos
responde con 0x91 o 0x92 sabremos que está funcionando correctamente.

Para saber que tenemos que mandarle exactamente al módulo para que nos entienda, en el manual se define el formato para pedir una dirección. Este fomato determina que el bit 7 debe valer 0 para escritura y 1 para
lectura. En los bits 6-1 se debe colocar la dirección del registro, y el bit 0 debe estar siempre a 0.SPI1

Por tanto, si queremos leer la dirección 0x37 (00110111) ponemos primero el ultimo bit a 0, desplezando un bit: (01101110) y añadiendo un bit al final (11101110 = 0xEE). Por tanto, deberemos enviar por la linea MOSI
el byte 0xEE. Además, el protocolo SPI requiere que para la respuesta por la linea MISO se siga generando reloj, por lo que hay que enviar un byte adicional vacío (0x00). Durante la transmision de este segundo byte,
el MRFC522 responderá con el número de versión.

**6. Controlador MRFC522 **
No me quedaba claro como se implementaba la librería del MFRC522, así que decidimos implementar nosotros el controlador leyendo el manual. Hemos creado las siguientes funciones:

	MFRC522_ReadReg
	MFRC522_WriteReg
	MFRC522_Init
	MFRC522_AntennaOn
	MRFC522_Transceive
	
Fallo con Trnasceive, al probar que la función funcionaba, estabamos inicialzando el MFRC522 con la tarjeta encima e inmediatamente después probamos a realizar una transmision. Al hacer esto, la tarjeta estaba respondiendo
con una señal espuria lo que producía que el receptor se activara detectando una señal muy corta que dejaba la FIFO a 0. Para evitar esto, activamos el registro RX_MODE_REG bit 4 que  hace que se ignoren las recepciones
de menos de 4 bits. También añadimos un delay de 10ms en la prueba entre la inicializacion del MFRC522 y la ejecución de Transceive, para dar tiempo a que la tarjeta se estabilice y que no se cuelen señales.
	
 
	