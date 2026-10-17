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