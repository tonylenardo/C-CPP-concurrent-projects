# paralelización-Concurrencia Declarativa

Una vez que la simulación de transferencia de calor fue construida mediante programación serial, se pudo observar que conforme más se quería aproximar el modelo a la realidad, se requerían casos de pruebas más precisos, es decir, casos con una gran cantidad de filas y columnas y con cambios de temperatura más pequeños, lo cual al mismo tiempo, imponen un mayor tiempo de duración al tomar más tiempo de procesar, por lo tanto se decidió paralelizar el programa con el fin de obtener un mejor desempeño, en este caso se decidió llevar a cabo la paralelización mediante el paradigma declarativo con la tecnología de openmp, para analizar si se consiguieron los resultados deseados se llevara a cabo el ciclo de optimización propuesto.

## Rendimiento

De manera inicial, se decide medir el rendimiento de la versión serial del programa con un caso de pruebas grandes, en este caso el job003, la medición se realizó en una computadora local con 16 núcleos, no se pudo utilizar el clúster de computadoras debido a que no está habilitado. La duración de este caso de pruebas fue de 461.916 segundos es decir aproximadamente 7 minutos.

## Profiling

Una vez que se analizó el tiempo de duración de la versión serial, se realizó profiling mediante la herramienta callgrind para identificar que partes del código requieren mayor procesamiento, y por lo tanto, identificar cuales partes del código son candidatas a paralelizar para mejor el rendimiento

Datos reportados por callgrind al correr la simulación con un solo hilo de ejecución, en donde se muestra el consumo de la subrutina calculate_temp.
![callgrind](img/../../img/callgrind.png)

Al utilizar callgrind y el programa de visualización kcachegrind se confirmó la conjetura del equipo de que la parte candidata a paralelizar es propiamente el cálculo de la temperatura de las placas.

## Diseño

Una vez analizados los resultados obtenidos, procedemos a proponer una potencial mejora en el codigo. En este caso, se utilizará concurrencia declarativa mediante la tecnología de openmp para paralelizar el programa, más específicamente, se utilizara la directiva de omp for para paralelizar la actualización de calor de las celdas, con la espera de que repartir el trabajo de recorrer la matriz y calcular la nueva temperatura, entre distintos hilos reduzca el tiempo de procesamiento.

## Análisis de rendimiento

# Simulación Concurrente
Grafico donde se muestra el incremento de velocidad y la eficiencia del programa al paralelizarlo.

![grafico](img/../../img/efficiency_speedup.png)

Una vez que se aplicó la paralelización y se probó su correctitud con distintos casos de prueba, se procedió a medir su rendimiento, para identificar si los cambios propuestos habían cumplido el propósito de mejor el rendimiento del programa. Luego de probarlo con el mismo caso de pruebas con el cual se midió inicialmente el rendimiento de la versión serial, nos damos cuenta de que dicha paralelización causo un incremento de velocidad de aproximadamente el 318% (speedup del 3.18) con respecto a la versión serial, utilizando 8 núcleos de la maquina a la vez, y al utilizar 16 núcleos de la máquina, se vio un incremento del 372% (speedup del 3.72) casi 4 veces más rápido con respecto a la versión serial, esto utilizando un caso de prueba grande como lo es job003. Por lo que, de manera conclusiva, podemos afirmar que la paralelización fue correcta y causo un aumento de desempeño significativo en el programa.

## Simulación Distribuida
Gráfico donde se muestra el incremento del desempeño y la eficiencia de las diferentes implementaciones de la simulación.
![grafico](../.../../img/speedup_efficiency.png)

Se utiliza la tecnología Open MPI para dividir el trabajo en distintos procesos, lo cual permite un incremento del desempeño considerable en la ejecución del programa al combinarlo con la tecnología OpenMP, lo que permite poder dividir el trabajo en distintas maquinas(procesos) que trabajan en paralelo usando varios hilos de ejecución para calcular y alcanzar el punto de equilibrio en la lámina, es importante aclarar que estas mediciones no se llegaron a utilizar en un clúster, lo cual impidió el poder representar verdaderamente el incremento del desempeño al utilizar Open MPI, por lo tanto las estadísticas y mediciones se verán afectadas en consecuencia. 