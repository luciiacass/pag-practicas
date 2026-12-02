//
// Created by luuca on 02/12/2026.
//

#ifndef P9_TEXTURE_H
#define P9_TEXTURE_H

#include <string>

#include "glad/glad.h"

namespace PAG {
    class Texture {
    private:
        GLuint textureID = 0;
        int width = 0; //int porque es numero de pixeles
        int height = 0;

    public:
        Texture();
        ~Texture();

        //impiden que se realicen copias de los objetos
        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        void load(const std::string &filename);
        void activate(GLuint unidad);
        GLuint getId();

    };
} // PAG

#endif //P9_TEXTURE_H