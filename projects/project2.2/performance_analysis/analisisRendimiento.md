# Análisis de rendimiento

## Simulación Concurrente
Datos reportados por callgrind al correr la simulación con un solo hilo de ejecución, en donde se muestra el consumo de la subrutina calculate_temp.
![callgrind](img/../../img/callgrind.png)

Gráfico donde se muestra el incremento de velocidad y la eficiencia del programa al paralelizarlo.
![grafico](img/../../img/efficiency_speedup.png)

Al utilizar callgrind y el programa de visualización kcachegrind se confirmó la conjetura del equipo de que la parte candidata a paralelizar es propiamente el cálculo de la temperatura de las placas, por lo cual se decidió utilizar la tecnología OpenMP para hacer dicha paralelización utilizando un mapeo estático por bloque, al aplicar dicha paralelización se vio reflejado un incremento de velocidad de aproximadamente el 318% (speedup del 3.18) con respecto a la versión serial, utilizando 8 núcleos de la maquina a la vez, y al utilizar 16 núcleos de la máquina, se vio un incremento del 372% (speedup del 3.72) casi 4 veces más rápido con respecto a la versión serial, esto utilizando un caso de prueba grande como lo es job003.

## Simulación Distribuida
Gráfico donde se muestra el incremento del desempeño y la eficiencia de las diferentes implementaciones de la simulación.
![grafico](../.../../img/speedup_efficiency.png)

Se utiliza la tecnología Open MPI para dividir el trabajo en distintos procesos, lo cual permite un incremento del desempeño considerable en la ejecución del programa al combinarlo con la tecnología OpenMP, lo que permite poder dividir el trabajo en distintas maquinas(procesos) que trabajan en paralelo usando varios hilos de ejecución para calcular y alcanzar el punto de equilibrio en la lámina, es importante aclarar que en estas mediciones no se llegó a utilizar un clúster para poder representar verdaderamente el incremento del desempeño al utilizar Open MPI, por lo tanto las estadísticas y mediciones se verán afectadas en consecuencia. 
