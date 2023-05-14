# Proyecto 1.1

## Descripción del problema

La primera parte del proyecto consiste en dos partes importantes, primero cambiar el codigo dado para el servidor web, que funciona de manera secuencial, en uno que funcione de forma concurrente, esto para tener la posibilidad de atender varias conexiones (clientes) al mismo tiempo. La segunda parte es que dentro de este servidor se debe implementar como unica WebApp (de momento) una función que realiza la conjetura de Goldbach.

## Manual de Usuario

Para crear e inicializar el servidor web, hay que crear el ejecutable en la terminal (Linux) dentro de la carpeta del proyecto usando el Makefile dado con el comando:

>/concurrent23a-proyects/projects/project1.1$ make clean && make

Para ejecutar el servidor, utilice el siguiente comando:

>/concurrent23a-proyects/projects/project1.1$ bin/project1.1

Tambien se puede escribir como primer argumento el puerto al que quiere que se ubique su local host (el numero debe ser mayor a 1024), si no escribe un primer argumento el host seria el 8080. Y como segundo argumento, indica la cantidad máxima de conexiones que permite el servidor, si no se añade se toma por defecto tantas conexiones como cpus hay en la maquina:

>$ ./project1.1 1234 4

Para acceder al servidor web, debe dirigirse a su buscador de preferencia y escribir localhost:"puerto". Por ejemplo si ingresó project1.1 1234 el local host deberia verse así:

>localhost:1234

Mientras el servidor web local siga corriendo, se puede cerrar la conexion dentro de la terminal con el comando:
>CTRL+C

## Creditos (Estudiante, Carnet, Correo Institucional)

Adrián Rivas Campos, C16457, <adrian.rivas@ucr.ac.cr>
Antony Leonardo Picado Alvarado, C15939, <antony.picado@ucr.ac.cr>
Dario Murillo Chaverri, C154096, <dario.murillo@ucr.ac.cr>
Sebastián Venegas Brenes, C18440, <sebastian.venegas@ucr.ac.cr>
