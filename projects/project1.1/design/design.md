# Diseño
## Diagrama de flujo de datos

![DataFlowDiagram](./img/DataFlowDiagram.svg)


En este diagrama de flujo de datos se muestra el recorrido desde que el usuario ingresa el número o grupo de números hasta que se resuelven sus respectivas sumas de goldbach y son devueltas al usuario, primeramente el usuario hace una solicitud para algún grupo de números a los cuales se quiere que se le calcule la suma de goldbach, dichas solicitudes son obtenidas por la clase httpServer y guardadas en un queue, dicha clase  maneja las solicitudes mediante Sockets los cuales son enviados del queue del servidor web hasta la clase httpConnectionHandler mediante el queue de consumo de dicha clase, httpConnectionHandler consume dichos sockets mediante el patrón productor-consumidor y los enruta a su respectiva aplicación para su respectivo cálculo de sumas de goldbach, dichos cálculos se realizan en la clase GoldbachCalculator y son devueltos a la clase GoldbachWebApp para mostrárselos al usuario.

## Pseudocodigo
....