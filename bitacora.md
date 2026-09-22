### Bitácora

#### 02/07/2025

- Decidí cambiar la escala a Pentatónica ya que son pocas notas y el mapeo debería ser mejor, pero por algun motivo está saltando entre notas. Revisando el tema de los angulos. Si todo va bien, podría ver la forma de switchear entre otras escalas
- Los angulos van de -60 a 60 (como los configure), esto implica que el dispositivo lo estoy poniendo de costado. Es decir, con la entrada USB mirando hacia arriba.
- La escala funciona bien, estoy pensando en agregar un botón para hacer octavas y un flex para cambiar la escala.
- Estoy trabajando con la responsividad. ¡Todavía no logro que se sineta natural y que se pueda cambiar a una nota distinta en la escala sin tener que pasar por el resto. El enfoque que voy a probar es detectar que estoy en una nota distinta y contar una cantidad de ciclos antes de hacerla efectiva, en lugar de contar los ciclos y luego checkear que nota es.


#### 09/07/25

- Modifiqué ligeramente el main.cpp para empezar a simular los diferentes estados del dispositivo (siendo estos modo de seleccion, modo de configuración y modo instrumento).
- Agregué la clase BLEConfig, no revisé bien el código pero mas o menos maneja las caracteristicas que quiero.
- Cree una app en expo y la estoy configurando para conectar con el esp32 por bluetooth. La app tiene distintas pantallas para configurar el blending, la rotacion y las escalas. todavía estoy WIP con la app. tengo dudas si dejarla en Expo o usar CLI
- Busqué los componentes que tengo en casa y tengo el sensor flex (pero creo que está roto). Tengo 2 botones y tengo el porta baterias. Aún no hice ninguna conexión pero debería empezar, al menos de una forma sensilla, unirlo a la protoboard o algo. Tengo que comprar un sensor flex.

#### 23/07/25

Estoy trabjando en la app. Configuraré para tener un bluetooth manager, pero estoy teniendo problemas con las benditas dependencias de expo. Luego implemente las vistas de configuración de escalas y de rango de rotación. Pero no las pude probar. La indea es que cuando haga nadar las dependencias, probar agregar el código que falta a la parte del proto y ver que al menos pueda conectar al telefono y compartir información (enviar y recibir)


#### 06/08/25

Corregí la app para enviar y recibir info al y desde el prototipo por bluetooth. Solo están las vistas de Distancia y Rotación listas, la de escala la dejo para despues de probar que funcione.
En el proto, refactoricé varias cosas. ahora el selector de modo maneja quien se ejecuta (config o isntrumento) y configuré el bluetooth. Pareciera estar todo ok, pero hay un error cuando se llama al set_value de la characteristic de distancia. El error parecía que era porque el float era demasiado grande y había un problema al pasarlo a char* y al metodo set_value, pero corregido eso sigue habiendo algun problema. Hay que revisar esto.

#### 19/09/25

Logré configurar para recibir la información del esp32 y poder mostrarla en el teléfono con la idea de dar una muestra de los valores actuales y así poder configurar desde la aplicación.
Queda pendiente configurar las características de rotación y rango de escala.

#### 30/09/25

terminé las configuraciones para leer los valores del esp y además ya estoy enviando debidamente la información de la app al esp y almacenando en la data en ka memoria interna del esp. Cone sto completo la aplicación y el ESP ya se comunican bidireccionalmente por lo que puedo escuchar los valores del ESP, configurar a gusto en la aplicación y guardar los cambios en la memoria del ESP. El siguiente paso es utilizar los valores almacenados en la memoria del esp, como parámetros limitantes a la hora de hacer las mediciones y encontrar una forma optima de medir distancia para simular el volumen o el on/off

#### 20/11/25

Hoy trabajé con el sensor touch como interfaz para ejecutar el cambio de escalas. Está funcionando (después tengo que integrarlo bien al esp32 porque ahora está puesto de forma simple). Después creé lo que llamé el SclasController que se va a encargar de leer este sensor, decidir sobre que escala debe estar posicionado y obteniendo la info del snesor de movimiento, calcular que nota debe sonar. Luego se envía por bluetooth. falta refactorizar algunas cosas relacionadas y hacer que todos los modulos lean del InternalMemoryManager donde está almacenada y definida la info custom del usuario.


#### 30/11/2025

Hoy terminé de refactorizar los modulos que necesitan leer del internal memory manager para lograr que sean lo mas independiente posibles. Restaría probár como funciona y debería comenzar a escribir el informe.
Por otro lado, tengo que arreglar el tema del manejo del volumen, por lo que volví a la idea de resistencia flexible, pero al ser muy caras encontré algunas formas baratas de hacerlo casero.
https://lucstechblog.blogspot.com/2018/04/flex-and-pressure-sensors.html
https://www.youtube.com/watch?v=b7zT94WV-Ek&feature=youtu.be
https://www-instructables-com.translate.goog/Haptic-Glove-With-DIY-Flex-Sensors/?_x_tr_sl=en&_x_tr_tl=es&_x_tr_hl=es&_x_tr_pto=tc

#### 23/12/2025

Hoy hice el Pinout del esp32 y todos los componentes para poder avanzar con el prototipo final y empezar a soldar.
Además busqué información sobre como bajar el consumo del dispositivo sin perder calidad.
Debería:
- bajar la velocidad del cpu a 80mhz (probar setCpuFrequencyMhz(80) en el setup)
- Usar Light sleep en vez de delay, para ahorrar energía. Probar
    esp_sleep_enable_timer_wakeup(10 * 1000);  // 10 ms
    esp_light_sleep_start();

#### 15/01/2026

Estuve trabjanado de a poco en este tiempo pero olvidé anotar en la bitácora. Lleve el proto del guante a una forma mas cercana a la final para empezar a probarl el feeling. Todavía no me convence. Necesito encontrar la forma de ubicar los sensores en el guante tal que se sienta comodo y ligero. Avancé con el refactor del código para integrar los 3 sensores nuevos, los 2 touch para sustain y scale switch y el sensor flex para el volumen. Si bien el código del guante ya es funcional con esto sensores, me queda corregir el envío de la información por bluetooth hacia la app de configuración. Eso v a a ser lo próximo que haga para considerar la parte de código del guante ok. Luego seguiría por terminar la correspondiente parte de la app de configuración y finalmente buscar el mejor feeling para el guante.
Terminado todo eso voy a terminar de escribir el informe.

#### 16/01/2026

Terminé de arreglar los problemas de envio de info entre guante y app. Solo hay un detalle que require actualizar la info enviada a la app luego de hacer el update de variables en el memory manager.
Me quedaría mejorar el feeling del guante y revisar las conexiones para que sean mas fijas y no se salgan tan facil.

#### 29/04/2026

Finalmente corregí los ultimos problemas en el esp respecto a enviar infomración (especialmente la del volumen) y la actualización de las variables en tiempo real una vez escrito en la ROM desde el setup (la app). Ajusté los elementos al guante pero sigo teniendo el problema de que los cables quedan un poco flojos y las mediciones no son muy fiables. Lo próximo es concentrarme en cerrar un diseño sencillo pero práctico para el guante y finalizar el informe.

#### 28/06/2026

Se implementó un nuevo módulo para incorporar un sensor hall con la intención de realizar pruebas para entneder como funcionaba y que tan ergonómico le resultaría a l usuario modificar parámetros con esto. Aún sigo explorando esta rama, pero a raíz de esto se ajustaron un gran número de clases, mejorando el código y haciendolo mas modular.
Además se volvió al esquema de cambio de notas con el giroscopio, pero se están explorando alternativas que se sientan "naturales" para la selección de escalas y envío de notas.
Al implementar nuevamnete un sensor touch, ahora con el único fin de decidir si enviar o no la nota marcada por el giro, se encontró esta acción realmente cómodoa. Por ende, una posible alternativa a las escalas podría ser no tener un selector de escalas, sino que los 3 dedos, con un respectivo sensor touch, tengan cada uno asignado una escala diferente. De esta forma, el usuario solo envía la nota marcada por el giroscopio, en la escala basada en el dedo que está enviando la señal de touch. A investigar esta nueva rama y potencialmente dejar el sensor hall para algo mas de expresividad y/o intensidad.

Hubo un problema de latencia ya que el loop del esp estaba esperando 20ms y eso hacía que el touch para decidir si enviar info midi o no tuviera un delay suficientemente perceptible.
Además de eso, el código del envío midi esaba enviando información mas rápido de lo que el buffer soportaba, por lo que se cortaba la conexión. Ahora agregué algunos guards para evitar la comunicación bluetooth a menos que haya un cambio real que requiera el envío de información y se eliminó tras esto, el delay del loop de 20ms dando como resultado un loop total de solo 2~3ms, imperceptible al oido, al menos en las pruebas. El delay y los errores del bluetooth quedaron así solucionados.

#### 22/09/2026

Una vez comprobada la forma de diseño final esperada para el prototipo se prosiguió a refactorizar todo el código basado en la experimentación previa. Ahora el código se predispone de forma modular, mucho mas clara y escalable permitiendo intercambiar componente y/o extender comportamiento. Además se refactorizó el DeviceModes para cambiar a estado de setup bajo la condición inicial de activar los 3 sensores touch a la vez mientras se esté dentro de los 2 segundos de inicialización del dispositivo.
Se agregaron los tests faltantes para las clases básicas de captura y selección. Queda pendiente retrabajar y agregar tests para los modulos bluetooth.