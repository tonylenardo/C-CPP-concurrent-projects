# Análisis de rendimiento
## Simulación Concurrente
Datos reportados por callgrind al correr la simulación con un solo hilo de ejecución, en donde se muestra el consumo de la subrutina calculate_temp.
![callgrind](img/../../img/callgrind.png)

Gráfico donde se muestra el incremento de velocidad y la eficiencia del programa al paralelizarlo.
![grafico](img/../../img/efficiency_speedup.png)

Al utilizar callgrind y el programa de visualización kcachegrind se confirmó la conjetura del equipo de que la parte candidata a paralelizar es propiamente el cálculo de la temperatura de las placas, por lo cual se decidió utilizar la tecnología OpenMP para hacer dicha paralelización utilizando un mapeo estático por bloque, al aplicar dicha paralelización se vio reflejado un incremento de velocidad de aproximadamente el 318% (speedup del 3.18) con respecto a la versión serial, utilizando 8 núcleos de la maquina a la vez, y al utilizar 16 núcleos de la máquina, se vio un incremento del 372% (speedup del 3.72) casi 4 veces más rápido con respecto a la versión serial, esto utilizando un caso de prueba grande como lo es job003.
