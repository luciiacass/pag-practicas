//
// Created by luuca on 21/09/2026.
//

#ifndef P2_RENDERER_H
#define P2_RENDERER_H

#include "Shader.h"
#include "Camera.h"
#include "Modelo.h"
#include "Material.h"
#include "Luz.h"
#include "Texture.h"


#include <string>
#include <vector>
#include <memory>

namespace PAG {

    enum class Visualizacion {
        solido,
        alambre,
        textura
    };

    class Renderer {
    private:
        static Renderer* instancia;
        Renderer ();

        float screenColor[4] = { 0.6, 0.6, 0.6, 1.0 };
        float differentIncrement[3] = { 0.06, 0.03, 0.02 };

        float color_limit ( float value );


        Shader shader;
        Camera camera;
        std::vector<Modelo*> modelos;
        std::vector<Luz> luces;


        Visualizacion modo_visualizacion = Visualizacion::solido;
        std::string metodoActual = "material";

        //metodos luces
        void selecSubrutina(const char* nombre,  const char* origenColor = "colorMaterial");
        void aplicarLuz(Luz& luz, glm::mat4& V);
        void dibujarModelos( glm::mat4& V, glm::mat4& P);

    public:
        virtual ~Renderer ();
        static Renderer& getInstancia ();



        //callbacks
        void refresh ();
        void reframe(int width, int height );
        void scroll (double xoffset, double yoffset );
        void info();
        void depth();

        const float* getScreenColor ();
        void setScreenColor ( const float* screenColor );

        void loadShaderProgram(const std::string& name);

        void inicializaOpenGL();

        void panCam(float angle);
        void tiltCam(float angle);
        void dollyCam(float dx, float dz);
        void craneCam(float dy);
        void orbitCam(float latitude, float longitude);
        void zoomCam(float angle);

        void moveCam(int mov, float dx, float dy);

        //void inicializaModelo();
        void inicializaModelos();
        void finalizaModelos();
        void loadOBJ(std::string path);
        int getNumModelos();
        void eliminaModelo(int index);
        std::string getNombreModelo(int indice);

        bool solapamiento(Modelo* modelo);
        void transformarModelo(int indice, float* traslacion, float* rotacion, float* escala);

        Material& getMaterial(int indice);
        void cambiarMaterialModelos(int indice,float* ambiente,float* difuso,float* especular,float exponent);

        void setVisualizacion(Visualizacion visualizacion);

        void inicializarLuces();
        int getNumLuces();
        void addLuz();
        void eliminaLuz(int indice);
        Luz& getLuz(int indice);
        void cambiarLuz(int indice, const Luz& luz);

        void loadTexture(int indice, const std::string& name);


    };
} // PAG

#endif //P2_RENDERER_H