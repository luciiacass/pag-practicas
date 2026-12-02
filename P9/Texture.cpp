//
// Created by luuca on 02/12/2026.
//

#include "Texture.h"

#include <stdexcept>

#include "lodepng.h" //permite leer imagenes PNG

#include <string>

namespace PAG {

    Texture::Texture() {}
    Texture::~Texture() {
        if (textureID != 0) {
            glDeleteTextures(1, &textureID);
        }
    }

    void Texture::load(const std::string& filename) {
        //leer la imagen
        std::vector<unsigned char> imagen;
        unsigned new_width, new_height;

        unsigned error = lodepng::decode(
            imagen, new_width, new_height, filename
        );

        if (error != 0) {
            throw std::runtime_error(
                "Error al cargar la textura " + filename +
                ": " + lodepng_error_text(error)
            );
        }

        //giro de imagen para usarla con OpenGL
        int componentes = 4;
        int incrementoAncho = new_width * componentes;

        for (int i = 0; i < new_height / 2; i++) {

            for (int j = 0; j < incrementoAncho; j++) {

                std::swap(
                    imagen[i * incrementoAncho + j],
                    imagen[(new_height - i - 1) * incrementoAncho + j]
                );

            }
        }

        //crear la textura
        GLuint nuevaTextura = 0;

        glGenTextures(1, &nuevaTextura);

        if (nuevaTextura == 0) {
            throw std::runtime_error(
                "No se ha podido crear la textura"
            );
        }

        glBindTexture(GL_TEXTURE_2D, nuevaTextura);

        //envio de la imagen
        glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,new_width,new_height,0,GL_RGBA,GL_UNSIGNED_BYTE,imagen.data());

        //parametros de la textura
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER,GL_LINEAR);

        glGenerateMipmap(GL_TEXTURE_2D);

        //sustituir la textura - se elimina la anterior cuando se cargue la nueva
        GLenum errorGL = glGetError();

        glBindTexture(GL_TEXTURE_2D, 0);

        if (errorGL != GL_NO_ERROR) {
            glDeleteTextures(1, &nuevaTextura);

            throw std::runtime_error(
                "Error de OpenGL al crear la textura: " +
                std::to_string(errorGL)
            );
        }

        if (textureID != 0) {
            glDeleteTextures(1, &textureID);
        }

        textureID = nuevaTextura;
        width = new_width;
        height = new_height;
    }

    void Texture::activate(GLuint unidad) {
        glActiveTexture(GL_TEXTURE0 + unidad);
        glBindTexture(GL_TEXTURE_2D, textureID);
    }

    GLuint Texture::getId() {
        return textureID;
    }
} // PAG