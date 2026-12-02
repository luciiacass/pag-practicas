# pag-p3


1. PAG::Renderer. Nueva clase que encapsula todas las llamadas a OpenGL. Esto permite cambiar utilizar otra biblioteca en lugas de GLFW y no tener que cambiar nada en Renderer.
2. Dear ImGui añadido con una ventana de mensajes y un control de color de fondo
3. PAG::Gui. Nueva clase que encapsula la biblioteca ImGui
4. main.cpp solo gestiona eventos con GLFW y GLAD y las ventanas

Con esto conseguimos que en vez de mostrar el color de fondo directamente, y cambiarlo moviendo el raton,
ahora solo se cambia el color de fondo con una ventana de control.
Estos cambios (y los movimientos del raton) se muestran en una ventana de mensajes


Renderer dibuja la escena, pero GUI es la interfaz de usuario, por eso debe volver a dibujarse en cada iteración
y no solo cuando se debe refrescar la escena porque ha habido un movimiento de ratón.

**CAMBIOS REALIZADOS:**
1. Representación de un triángulo
    - Nuevos atributos (identificadores de los objetos OpenGL)
    - creaShaderProgram(); crea, compila y enlaza el shader program
    - creaModelo(); crea el VAO (contiene VBO e IBO), los VBO (3 vertices con su pos y color) y el IBO (orden vertices) del triángulo
    - el destructor libera todos los recursos

2. Comprobación de errores, lanzando una excepcion que se muestra en la ventana de mensajes
3. Ficheros aparte con los shaders del triángulo
    - con readFile()
4. Se le añade colores a los vértices del triángulo con un segundo atributo.
    - Implementado tanto de forma entrelazada como no entrelazada

**¿POR QUÉ SE DEFORMA EL TRIANGULO AL REDIMENSIONAR LA VENTANA?**
 
Cuando se crea una ventana, esta se inicializa en el espacio de coordenadas normalizadas(-1,-1) - (1,1).
El último paso de renderizar es 'mover' ese cuadrado a los pixeles que queramos con una formula -> 
x = w(x + 1)/2
y = h(y + 1)/2

Es decir, los vertices del triángulo se determinan en el espacio de coordenadas y el viewport 'recalcula' todas las coordenadas.
Se aplica la formula en los 3 vértices por lo que estos se 'mueven' con la pantalla.

Esto sucede en nuestro codigo ya que no aplicamos ninguna transformación para evitarlo.
Habría que aplicar una transformación de proyección, aplicando una matriz de proyección que incluta la relacion de aspecto (w/h)


# pag-p4
**CAMBIOS REALIZADOS:**
1. Desacoplamiento de shader programs. En la práctica anterior se realizaba en PAG::Renderer, ahora se encarga PAG::Shader
   - Se ha movido el método create de Renderer a Shader, con el cambio de que ahora se usan identificadores temporales.
   De esa forma el shader anterior solo se elimina cuando el sustituto ha compilado, evitando que la aplicación use un shader erróneo.
   - Sin embargo se ha definido un objeto shader en Renderer, para poder usarlo durante el renderizado, pero sin crearlo ni nada.
2. Nueva caja en la interfaz para añadir los shaders desde pantalla con un botón 'load'
   - Si se produce un error, se muestra en pantalla
3. El triángulo no se muestra de primeras, si no que aparece en pantalla al cargar un shader válido

Responsabilidad de cada clase (antes->ahora):
- Renderer: dibujaba la escena, gestionando los shader -> dibuja la escena y usa un objeto shader
- GUI: interfaz de usuario (pantalla de mensajes, color y triangulo) -> interfaz de usuario (pantalla de mensajes, color y carga de shader)
- Shader: no existía -> gestiona los shaders

# pag-p5
**SOPORTE PARA LA CÁMARA**
1. Nueva clase con los siguientes atributos:
- pos: posicion de la camara
- la: punto al que mira la camara
- u,v,n: ejes del sistema de coordenadas
- zNear y zFar: planos de recorte
- width, height: dimensiones del viewport

Además de un metodo para calcular los ejes locales de la camara, a partir de su posicion y el punto al que mira

2. Se obtienen las matrices de vision y proyección, que son pasadas al render para calcular MVP = P * V.
Con esta matriz:
- El vertex shader transforma las posiciones de los vértices
- El renderer redimensiona la ventana de la camara para mantener la relacion de aspecto

3. Movimientos de camara: Pan, Tilt, Dolly, Crane, Orbit, Zoom

4. Cambios en render:
- Objeto Camera
- Modificacion del metodo refresh para calcular MVP y enviarla al shader
- Metodo moveCam para poder usar los movimientos del raton para cambios de la camara
- Metodos para obtener todos los movimientos de la camara

5. Cambios en GUI:
- Nueva ventana para los movimientos de la camara
- Contiene un desplegable y distintos botones en funcion del movimiento que se seleccione

6. Callback para mover la camara con el ratón:
Se utilizan los valores obtenidos de la ventana de la camara para establecer la magnitud de movimiento.
El valor que se obtiene se divide en 100 pixeles para convertir el movimiento del raton en distancias.
Cuando se clicka el raton dentro de una de las otras ventanas, no se mueve la camara



**INSTRUCCIONES**
1. Introducir shader/pag03 en la ventana 'Shader Program' y pulsar Load.
2. Se muestra un triángulo en pantalla
3. Seleccionar un movimiento en el desplegable de la ventana 'Camara virtual'
4. Seleccionar un angulo o distancia
5. Mover la camara con los botones de la venta o con el botón izquierdo del ratón y desplazando
6. Usar la rueda del ratón o la ventana 'Color de fondo' para cambiar el color del fondo.



**DIAGRAMA DE CLASES UML**

## Diagrama de clases UML

```mermaid
classDiagram
    direction TB

    class GUI {
        -int camMov
        -float camAngle
        -float camDist
        -float latitude
        -float longitude
        -cameraWindow()
        +getInstancia()
        +getCamMov()
        +getCameraAngle()
        +getCameraDistance()
        +getOrbitLatitude()
        +getOrbitLongitude()
        +movementMouse()
    }

    class Camera {
        -vec3 pos
        -vec3 la
        -vec3 u
        -vec3 v
        -vec3 n
        -float fovX
        -float zNear
        -float zFar
        -int width
        -int height
        -userfriendlyAxes()
        +getViewMatrix()
        +getProjectionMatrix()
        +setViewport(width, height)
        +pan(angle)
        +tilt(angle)
        +dolly(dx, dz)
        +crane(dy)
        +orbit(latitude, longitude)
        +zoom(angle)
    }

    class Renderer {
        -Shader shader
        -Camera camera
        -GLuint idVAO
        -GLuint idVBO
        -GLuint idIBO
        +getInstancia()
        +refresh()
        +reframe(width, height)
        +loadShaderProgram(name)
        +creaModelo()
        +panCam(angle)
        +tiltCam(angle)
        +dollyCam(dx, dz)
        +craneCam(dy)
        +orbitCam(latitude, longitude)
        +zoomCam(angle)
        +moveCam(mov, dx, dy)
    }

    class Shader {
        -GLuint idVS
        -GLuint idFS
        -GLuint idSP
        -readFile(filename)
        +create(name)
        +getId()
    }

    Renderer *-- Camera : contiene
    Renderer *-- Shader : contiene
    GUI ..> Renderer : solicita movimientos
    Renderer ..> GUI : consulta controles
```

# pag-p6
1. Posibilidad de incluir una transformación de modelado:
Se ha definido una instacia de modelo y una matriz por cada objeto.
Esto permite aplicar transformaciones en un objeto sin afectar a los demás.
2. Cargar modelos en formato OBJ:
Uso de la biblioteca Assimp con las opciones aiProcess_JoinIdenticalVertices, aiProcess_Triangulate y aiProcess_GenSmoothNormals.
Estos atributos permiten unir los vértices, triangular las caras y generar normales suaves.
Se recorren las mallas de cada archivo y se concatenan sus vértices e índices para almacenarlo en único conjunto de buffers
3. Más de un modelo al mismo tiempo:
Implementación de un vector std::vector<Modelo*> en la clase Renderer, que permite almacenar y gestionar modelos simultaneamente.
Se ha usado punteros para acceder a los objetos creados dinámicamente, permitiendo añadirlos, eliminarlos y modificar sus transformaciones de forma individual.
4. Carga y eliminación desde la interfaz:
Se elige un objeto desde un desplegable que contiene una carpeta con todos los objetos.
Se elimina seleccionandolo en el desplegable de modelos cargados.
5. Coexistir varios modelos
Se ha definido una 'caja delimitadora' alrededor de cada modelo para que al incluir un nuevo modelo estos no solapen.
Para añadirlos de forma aleatoria por la pantalla, se han delimitado las coordeandas que está 'viendo' la cámara en ese momento. El centro del modelo debe ubicarse dentro de esas coordenadas.
Si la coordenada aleatoria hace que la 'caja limitadora' solapa con algun modelo ya incluido, esta se vuelve a calcular.
6. Transformacion de los modelos:
Se ha implementado una nueva ventana que permite implementar transformaciones básicas en los modelos seleccionados
7. Visualización de los modelos
En un inicio todos los vértices de los modelos tenían asignado el color blanco, lo que impedía apreciar su volumen.
Ahora,  se ha implementado un sombreado básico calculado a partir de las normales de los vértices y una dirección de luz fija.


**DIAGRAMA DE CLASES UML**

## Diagrama de clases UML

```mermaid
classDiagram
    direction LR

    class Renderer {
        -static Renderer* instancia
        -float[4] screenColor
        -float[3] differentIncrement
        -Shader shader
        -Camera camera
        -vector~Modelo*~ modelos
        -Renderer()
        -float color_limit(float value)
        +static Renderer& getInstancia()
        +refresh() void
        +reframe(int width, int height) void
        +depth() void
        +loadShaderProgram(string name) void
        +loadOBJ(string path) void
        +eliminaModelo(int indice) void
        +getNumModelos() int
        +getNombreModelo(int indice) string
        +solapamiento(Modelo* nuevo) bool
        +transformarModelo(int indice, float* traslacion, float* rotacion, float* escala) void
        +finalizaModelos() void
        +moveCam(int mov, float dx, float dy) void
    }

    class Modelo {
        -GLuint idVAO
        -GLuint idVBO
        -GLuint idIBO
        -int indexCount
        -mat4 matModelo
        -string nombre
        -vec3 min
        -vec3 max
        +Modelo()
        +~Modelo()
        +create() void
        +draw() void
        +loadobj(string path) void
        +setMatriz(mat4 mat) void
        +getMatriz() mat4
        +getNombre() string
        +getmin() vec3
        +getmax() vec3
    }

    class Camera {
        -vec3 pos
        -vec3 la
        -vec3 u
        -vec3 v
        -vec3 n
        -float fovX
        -float zNear
        -float zFar
        -int width
        -int height
        -userfriendlyAxes() void
        +Camera()
        +getViewMatrix() mat4
        +getProjectionMatrix() mat4
        +setViewport(int width, int height) void
        +pan(float angle) void
        +tilt(float angle) void
        +dolly(float dx, float dz) void
        +crane(float dy) void
        +orbit(float latitude, float longitude) void
        +zoom(float angle) void
    }

    class Shader {
        -GLuint idVS
        -GLuint idFS
        -GLuint idSP
        -readFile(string filename) string
        +Shader()
        +~Shader()
        +create(string name) void
        +getId() GLuint
    }

    class GUI {
        -static GUI* instancia
        -vector~string~ messages
        -float[3] bgColor
        -string shaderName
        -int camMov
        -string rutaModelo
        -string archivoSeleccionado
        -int modeloSeleccionado
        -float[3] traslacion
        -float[3] rotacion
        -float[3] escala
        -bool cargarModelo
        -bool eliminarModelo
        -bool transformacion
        -GUI()
        -modelsWindow() void
        -transformWindow() void
        -cameraWindow() void
        +static GUI& getInstancia()
        +init(GLFWwindow* window) void
        +shutdown() void
        +newFrame() void
        +draw() void
        +render() void
        +addMessage(string message) void
        +hasLoadModelPressed() bool
        +hasDeleteModelPressed() bool
        +hasTransformPressed() bool
        +getSelectedModel() int
        +getModelPath() string
        +getTraslacion() float*
        +getRotacion() float*
        +getEscala() float*
    }

    Renderer "1" *-- "1" Shader 
    Renderer "1" *-- "1" Camera 
    Renderer "1" *-- "0..*" Modelo 
    GUI ..> Renderer 
```


# pag-p7
1. Clase Material. Almacena el color ambiente, diguso y especular con sus componentes RGB, además del exponente del brillo especular.
2. Atributo material en la clase modelo. Esto permite que cada modelo tenga su propio material
   Render accede a cada material y es el encargado de mostrarlo
3. En la interfaz se ha añadido una ventana para contolar los colores ambiente, difuso y especular de cada modelo. 
   Cada modelo tiene los suyos por lo que cuando se selecciona otro modelo, se muestra sus valores.
4. Seleccion de modo de visualizacion (solido o alambre) de cada objeto.
   Se ha creado otra pantalla en la interfaz para seleccionarlo. 
   Si es solido, se selecciona en el shader el materialDifuso y si es alambre, se selecciona el color rojo. Esto se realiza con subrutinas


**INSTRUCCIONES**
1. Introducir shader/pag03 en la ventana 'Shader Program' y pulsar Load.
2. Seleccionar un modelo en la venta de modelos y cargarlo.
3. Abrir la ventana propiedades del material y modificar los colores ambiente, difuso, especular y exponenete.
4. Seleccionar el modo de visualizacion (solido o alambre)
5. Mover la camara
6. Transformar el modelo
7. Cambiar el fondo tanto con la pantalla correspondiente o con la rueda del raton.



```mermaid
classDiagram
    direction LR

    class Renderer {
        -static Renderer* instancia
        -Shader shader
        -Camera camera
        -vector~Modelo*~ modelos
        -Visualizacion modo_visualizacion
        +static getInstancia() Renderer&
        +refresh() void
        +reframe(int width, int height) void
        +loadShaderProgram(string name) void
        +loadOBJ(string path) void
        +eliminaModelo(int indice) void
        +getNumModelos() int
        +getNombreModelo(int indice) string
        +transformarModelo(int indice, float* traslacion, float* rotacion, float* escala) void
        +getMaterial(int indice) Material&
        +cambiarMaterialModelos(int indice, float* ambiente, float* difuso, float* especular, float exponente) void
        +setVisualizacion(Visualizacion visualizacion) void
    }

    class Modelo {
        -GLuint idVAO
        -GLuint idVBO
        -GLuint idIBO
        -int indexCount
        -mat4 matModelo
        -string nombre
        -vec3 min
        -vec3 max
        -Material material
        +create() void
        +draw() void
        +loadobj(string path) void
        +setMatriz(mat4 mat) void
        +getMatriz() mat4
        +getNombre() string
        +getMaterial() Material&
    }

    class Material {
        -float[3] ambiente
        -float[3] difuso
        -float[3] especular
        -float exp
        +getAmbiente() float*
        +getDifuso() float*
        +getEspecular() float*
        +getExponent() float
        +setAmbiente(float* a) void
        +setDifuso(float* d) void
        +setEspecular(float* e) void
        +setExponente(float e) void
    }

    class Camera {
        -vec3 pos
        -vec3 la
        -vec3 u
        -vec3 v
        -vec3 n
        +getViewMatrix() mat4
        +getProjectionMatrix() mat4
        +setViewport(int width, int height) void
        +pan(float angle) void
        +tilt(float angle) void
        +dolly(float dx, float dz) void
        +crane(float dy) void
        +orbit(float latitude, float longitude) void
        +zoom(float angle) void
    }

    class Shader {
        -GLuint idVS
        -GLuint idFS
        -GLuint idSP
        +create(string name) void
        +getId() GLuint
    }

    class GUI {
        -static GUI* instancia
        -int modeloSeleccionado
        -float[3] colorAmbiente
        -float[3] colorDifuso
        -float[3] colorEspecular
        -float exponente
        -bool materialChanged
        -int modoVisualizacion
        +static getInstancia() GUI&
        +draw() void
        +modelsWindow() void
        +materialWindow() void
        +getSelectedModel() int
        +hasMaterialChanged() bool
        +getColorDifuso() float*
        +getModoVisualizacion() int
    }

    class Visualizacion {
        <<enumeration>>
        solido
        alambre
    }

    Renderer "1" *-- "1" Shader : contiene
    Renderer "1" *-- "1" Camera : contiene
    Renderer "1" *-- "0..*" Modelo : gestiona
    Modelo "1" *-- "1" Material : contiene
    Renderer --> Visualizacion : utiliza
    GUI ..> Renderer : solicita cambios
```
# pag-p8
CAMBIOS REALIZADOS:
1. Clase Luz para almacenar los atributos de los cuatro tipos de iluminación
2. Almacenamiento de luces. Vector<luz> en la clase Renderer para tener varias luces en la escena al mismo tiempo
   Se crea una luz de cada tipo al inicio y se pueden ir añadiendo o eliminando
3. Sustitución del color de los vértices por las normales. Ahora los colores se obtienen de las propiedades del material
4. Vertex shader -> dos matrices nuevas MV y mNormal
5. Fragment shader -> nuevas subrutinas para cada iluminación
6. Cambios en Renderer
   - división del método refresh() en varios métodos
   - selecSubrutina() para seleccionar la subrutina y aplicarla
   - aplicarLuz() selecciona el tipo de iluminación y envía las propiedades de la luz al shader.
   - dibujarModelos(): recorre los modelos, calcula sus matrices, envía las propiedades de sus materiales y los dibuja.
7. Rendering multipasada. Se realiza una pasada de renderizado por cada luz activa de la escena
8. Gestión de luces en la interfaz. Permite añadir, eliminar, seleccionar, activar y desactivar luces

**DIAGRAMA DE CLASES UML**

![Diagrama de clases UML - Practica 8](UML_P8.png)

# pag-p9
CAMBIOS REALIZADOS:
1. Creación de la clase Textura, con la biblioteca LodePNG para cargar imágenes PNG
2. Modificación en la clase Modelo, para obtener las coordeandas de textura
3. A cada material se añade un objeto de textura
4. Modificación en los shaders para añadir una subrutina que permite elegir entre el color del material y el de la textura
5. Cambios en Renderer para la gestión de dos subrutinas 
6. Cambios en la interfaz para añadir un nuevo modo de visualizacion de cada modelo (visualizacion de texturas)

CONSIDERACIONES:
- Si un modelo no dispone de coordenadas UV o no tiene una textura asignada, se representa utilizando las propiedades de su material.
- Se impide la copia de objetos de tipo Texture para evitar que varios objetos gestionen el mismo identificador de OpenGL.
- Al eliminar un modelo, también se destruye su material y se liberan los recursos correspondientes a su textura.



## DIAGRAMA DE CLASES UML

```mermaid
classDiagram

    class Renderer {
        -Renderer* instancia
        -Shader shader
        -Camera camera
        -vector~Modelo*~ modelos
        -vector~Luz~ luces
        -Visualizacion modo_visualizacion
        -string metodoActual
        +getInstancia()
        +refresh()
        +loadOBJ()
        +loadShaderProgram()
        +loadTexture()
        +setVisualizacion()
        +eliminaModelo()
        +finalizaModelos()
        -selecSubrutina()
        -aplicarLuz()
        -dibujarModelos()
    }

    class GUI {
        -GUI* instancia
        -int modeloSeleccionado
        -int modo_visualizacion
        -string rutaTextura
        -string texturaSeleccionada
        -bool cargarTextura
        +getInstancia()
        +init()
        +draw()
        +render()
        +addMessage()
        +hasLoadTexturePressed()
        +getTexturePath()
        -modelsWindow()
        -materialWindow()
        -visualizacionWindow()
        -lucesWindow()
        -texturasWindow()
    }

    class Shader {
        -GLuint idVS
        -GLuint idFS
        -GLuint idSP
        +create()
        +getId()
        -readFile()
    }

    class Camera {
        -vec3 pos
        -vec3 la
        -vec3 u
        -vec3 v
        -vec3 n
        -float fovX
        -float zNear
        -float zFar
        +getViewMatrix()
        +getProjectionMatrix()
        +pan()
        +tilt()
        +dolly()
        +crane()
        +orbit()
        +zoom()
    }

    class Modelo {
        -GLuint idVAO
        -GLuint idVBO
        -GLuint idIBO
        -int indexCount
        -bool tieneTexturaUV
        -mat4 matModelo
        -Material material
        +create()
        +loadobj()
        +draw()
        +getMaterial()
        +hasTextureCoords()
        +getMatriz()
        +setMatriz()
    }

    class Material {
        -float ambiente
        -float difuso
        -float especular
        -float exp
        -Texture textura
        +getAmbiente()
        +getDifuso()
        +getEspecular()
        +getExponent()
        +loadTexture()
        +hasTexture()
        +getTexture()
    }

    class Luz {
        -tipoLuz tipo_luz
        -vec3 Ia
        -vec3 Id
        -vec3 Is
        -vec3 posicion
        -vec3 direccion
        -float gamma
        -float s
        -bool active
        +getTipo()
        +setTipo()
        +getActiva()
        +setActiva()
    }

    class Texture {
        -GLuint textureID
        -int width
        -int height
        +Texture()
        +load()
        +activate()
        +getId()
    }

    class Visualizacion {
        <<enumeration>>
        solido
        alambre
        textura
    }

    class tipoLuz {
        <<enumeration>>
        ambiente
        puntual
        direccional
        foco
    }

    Renderer "1" *-- "1" Shader
    Renderer "1" *-- "1" Camera
    Renderer "1" *-- "0..*" Modelo
    Renderer "1" *-- "0..*" Luz

    Modelo "1" *-- "1" Material
    Material "1" *-- "1" Texture

    GUI ..> Renderer
    Renderer ..> GUI
    GUI "1" *-- "1" Luz : luzEditada

    Renderer --> Visualizacion
    Luz --> tipoLuz
```

