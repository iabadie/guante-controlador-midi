# Manual de uso — Guante musical


El guante es un controlador midi que se ejecuta moviendo la mano y utilizando los dedos. Se puede conectar  por Bluetooth a una PC o un celular. Tiene tres sensores táctiles (uno por dedo), un giroscopio sobre la mano y una placa ESP32 con batería. Una app para el celular permite configurar las escalas y los rangos de movimiento.


## 1. Como utilizarlo

El guante tiene dos modos de uso entre los que se puede elegir durante los primeros 2 segundos luego del encendido.

### Modo Configuración

Para entrar al modo configuración, enciende el guante y toca los 3 sensores de los dedos a la vez antes de que pasen 2 s. Una vez dentro del modo, cualquier dispositivo bluetooth podrá reconocerlo con el nombre de "Hand Music Proto". Utilizando la app de configuración se puede conectar con el dispositivo y comenzar a configurar sus valores.


### Modo Ejecución

Para entrar al modo ejecución, enciende el guante sin activar ninguno de los 3 sensores, durante 2 segundos. Luego de eso el guante se repsentará por bluetooth con el nombre de "Ble Instrument Test". Se puede conectar con cualquier PC o Dispositivo móvil.


### Reiniciar

Para pasar de un modo a otro hay que apagar y volver a encender el guante.


## 2. Configurar el guante con la app

1. Enciender el guante en modo configuración.
2. Abrir la app  de configuración y tocar **Emparejar Dispositivo**. Cuando el dispositivo se muestre conectado aparecerá un menú de configuración.
3. Entrar a una de las tres pantallas.
4. Modificar los valores y toca **Cargar configuración en dispositivo** para que la nueva configuración se guarde de forma permantente en el guante. Repite en cada pantalla que quieras cambiar la configuración.

La aplicación permite configurar 3 distintas escalas musicales, el rango de movimiento del selector de notas y el rango de movimiento del selector de expresividad.


## 3. Conectar el guante a la PC o al celular

1. Enciender el guante en modo instrumento.
2. Conectar el dispositivo **BLE Instrument Test** según el equipo a utilizar. Ejemplo:
    - **Mac:** abrir **Bluetooth MIDI** y conectar. Luego abrir GarageBand o cualquier DAW, crear una pista de instrumento y eligir el guante como entrada MIDI.
    - **Android:** conéctar desde el Bluetooth del teléfono y abrir una aplicación con instrumentos virtuales que soporte MIDI Bluetooth


## 4. Como funciona la ejecución

Cada uno de los sensores de los dedos del guante corresponden a una escala diferente. Si un sensor está activo, la escala relacionada será la activa.
En el dorso de la mano se encuentra un sensor giroscópio. Al mover la muñeca de lado a lado, el guante cambiará de nota según las notas configurada en la escala activa.
Utilizando el mismo sensor, inclinando la mano para arriba y para abajo se podrá aumentar o disminuir la expresividad, como parámetro de intensidad de ejecución.

Si ninguna escala está activada, se considerará como silencio. Si 2 escalas cualquiera o más están activas, se considera la última nota en ejecución como una nota sostenida. Esta nota quedará sonando de forma fija hasta que se decida desactivar todas las escalas o dejar solo 1 activa, eliminando el efecto de sostenido en pos de la nueva disposición.

Al desconectar el Bluetooth, el guante apaga todas las notas.


## 5. Reemplazo de módulos (conectores JST)

Cada periférico se conecta a la placa con su propio conector JST y un cable etiquetado. Para cambiar un módulo, apaga el guante, desconecta el conector y conecta el nuevo en el mismo lugar. El sistema soporta el intercambio de ciertos sensores equivalentes. Para mas detalle revisar el apartado técnico el repositorio.



