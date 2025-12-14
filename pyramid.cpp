#include "pyramid.h"

#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

Pyramid::Pyramid(Shader *shader_program) : shader_program_(shader_program->get_id()) {

    GLfloat vertex_buffer_data[] = { // On crée les 5 sommets de la pyramide (les 5 combinaisons de 3 coordonées a gauche) puis à droite on affecte a chaque sommets une couleur pour pouvoir réaliser le gradient.
        0.0f,  0.5f,  0.0f,   1.0f, 0.0f, 0.0f,
        0.5f, -0.5f,  0.5f,   0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.0f,
        0.5f, -0.5f, -0.5f,   1.0f, 0.0f, 1.0f
    };

    GLuint indices[] = {
        
        //Les coordonées des faces latérales
        0, 1, 2,
        0, 4, 1,
        0, 2, 3,
        0, 3, 4,

        //Les coordonées des triangles formant la base.
        1, 2, 3,
        1, 3, 4
    };

    glGenVertexArrays(1, &VAO); //Création du VAO
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO); //Création du VBO
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertex_buffer_data), vertex_buffer_data, GL_STATIC_DRAW);

    glGenBuffers(1, &IBO); //Création du IBO pour relier le tableau indices avec le vertex_buffer_data
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer( //On précise les attributs des sommets.
        0, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float),
        (void*)0
    );
    glEnableVertexAttribArray(0);

    glVertexAttribPointer( //On précise les attributs des couleurs (vec3 color)
        1, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float),
        (void*)(3 * sizeof(float))
    );
    glEnableVertexAttribArray(1);
    glEnable(GL_DEPTH_TEST); //On active la perception de la profondeur pour le moteur graphique.


}

Pyramid::~Pyramid() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void Pyramid::draw()
{
    glUseProgram(this->shader_program_);
    glBindVertexArray(VAO);

    static float angle = 0.0f;
    angle += 0.01f;
    glm::mat4 rotation = glm::rotate( //matrice de rotation selon l'axe y.
        glm::mat4(1.0f),
        angle,
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

    glm::mat4 translation = glm::translate( //matrice de translation (ici il n'y a pas de translation effectuée).
        glm::mat4(1.0f),
        glm::vec3(0.0f, 0.0f, 0.0f)
    );

    glm::mat4 scale = glm::scale( //matrice de taille (ne change pas également ici).
        glm::mat4(1.0f),
        glm::vec3(1.0f, 1.0f, 1.0f)
    );

    glm::mat4 model = rotation * scale; //on crée une matrice model pour simplement facilité les calculs dans le shader.

    glm::mat4 view = glm::translate( //On recule la caméra pour ne pas que la vue se fasse "dans" la pyramide.
        glm::mat4(1.0f),
        glm::vec3(0.0f, 0.0f, -3.0f)
    );


    glm::mat4 projection = glm::perspective( //On crée la matrice perspective pour permettre a notre scène 3D "d'exister" et crée cette illusion de profondeur.
        glm::radians(45.0f),
        800.0f / 600.0f,
        0.1f,
        100.0f
    );

    GLuint locModel = glGetUniformLocation(shader_program_, "model"); //On envoie les 3 matrices uniformisée au shader.
    glUniformMatrix4fv(locModel, 1, GL_FALSE, glm::value_ptr(model));

    GLuint locView = glGetUniformLocation(shader_program_, "view");
    glUniformMatrix4fv(locView, 1, GL_FALSE, glm::value_ptr(view));

    GLuint locProj = glGetUniformLocation(shader_program_, "projection");
    glUniformMatrix4fv(locProj, 1, GL_FALSE, glm::value_ptr(projection));


    glDrawElements(GL_TRIANGLES, 18, GL_UNSIGNED_INT, 0); //6 trianges donc 18 sommets.
}

void Pyramid::key_handler(int key) {
    return;
}