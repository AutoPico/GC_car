
/****************************************************************************************

    CarGL (Objects.cpp)

    Grado en Ingenier�a Multimedia.
    Pr�ctica de Gr�ficos por Computador.
    OpenGL con Shaders.
  ---------------------------------------------------------------------------------------

    2012 - 2022 (C) Juan Antonio Puchol Garc�a (puchol@dccia.ua.es)


*****************************************************************************************/

#include "Objects.h"
#include <GL/glui.h>
#include <glm/gtc/matrix_inverse.hpp>

#include "load3ds.c"

// Variable para inicializar los vectores correpondientes con los valores iniciales
GLfloat light0_ambient_c[4]  = {   0.2f,   0.2f,  0.2f, 1.0f };
GLfloat light0_diffuse_c[4]  = {   0.8f,   0.8f,  0.8f, 1.0f };
GLfloat light0_specular_c[4] = {   0.0f,   0.0f,  0.0f, 1.0f };
GLfloat light0_position_c[4] = {-5.0f, 10.0f, 8.0f, 1.0f };

GLfloat light1_ambient_c[4]  = {   0.0f,   0.0f,  0.0f, 1.0f };
GLfloat light1_diffuse_c[4]  = {   0.8f,   0.8f,  0.8f, 1.0f };
GLfloat light1_specular_c[4] = {   0.0f,   0.0f,  0.0f, 1.0f };
GLfloat light1_position_c[4] = {   5.0f, 10.0f, -8.0f, 1.0f };

GLfloat mat_ambient_c[4]    = { 0.2f, 0.2f, 0.2f, 1.0f };
GLfloat mat_diffuse_c[4]    = { 0.8f, 0.8f, 0.8f, 1.0f };
GLfloat mat_specular_c[4]   = { 0.0f, 0.0f, 0.0f, 1.0f };
GLfloat mat_shininess_c[1] = { 100.0f };

// Matriz de 4x4 = (I)
float view_rotate_c[16] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };
float view_position_c[3] = { 0.0, -2.0, -9.0 };

float coloresc_c[2][4] = { {0.8, 0.5, 0.0, 1.0}, {0.5, 0.5, 0.5, 1.0}}; // Color del coche
float coloresr_c[2][4] = { {0.3, 0.3, 0.3, 1.0}, {1.0, 1.0, 1.0, 1.0}}; // Color de la carretera

//************************************************************** Variables de clase

TEscena escena;
TGui    gui;

//************************************************************** Clase TPrimitiva

TPrimitiva::TPrimitiva(int DL, int t)
{

    ID   = DL;
    tipo = t;
    heading = 0.0f;
    rr = 0.0f;
    steering = 0.0f;

    sx = sy = sz = 1;
    rx = ry = rz = 0;
	switch (tipo) {
		case CARRETERA_ID: {  // Creaci�n de la carretera
		    tx = ty = tz = 0;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por v�rtice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/carretera.3ds", &num_vertices0);
            modelo1 = Load3DS("../../Modelos/Lines.3ds", &num_vertices1);

            break;
		}
		case EDIFICIO_ID: {  // Creaci�n de la carretera
		    tz = ty = 0;
            tx = -27;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por v�rtice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/Edificio.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
        case ALGA_ID: {  // Creacin de la carretera
		    tz = ty = 0;
            tx = -27;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por v�rtice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/algas.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
        case ANCLA_ID: {  // Creacin de la carretera
		    tz = ty = 0;
            tx = -27;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por v�rtice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/ancla.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
        case SUELO_ID: {  // Creacin de la carretera
		    tz = ty = 0;
            tx = -27;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por v�rtice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/suelo.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
		case COCHE_ID: { // Creaci�n del coche

		    tx = -2.0;
		    ty =  0.0;
		    tz =  0.0;
		    rr =  0.0;

		    memcpy(colores, coloresc_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por v�rtice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/coche.3ds", &num_vertices0);
            modelo1 = Load3DS("../../Modelos/ruedas.3ds", &num_vertices1);
            break;
		}
		case PINA_ID: {  // Creaci�n de la carretera
		    tz = ty = 0;
            tx = -27;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por v�rtice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/pina.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
        case CALAMARDO_ID: {  // Creacin de la carretera
		    tz = ty = 0;
            tx = -27;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por v�rtice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/calamardo.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
        case PATRICIO_ID: {  // Creacin de la carretera
		    tz = ty = 0;
            tx = -27;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por v�rtice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/patricio.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
        case CRUSTACEO_ID: {  // Creacin de la carretera
		    tz = ty = 0;
            tx = -27;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por v�rtice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/crustaceo.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
        case ARBOL_ID: {  // Creacin de la carretera
		    tz = ty = 0;
            tx = -27;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por v�rtice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/arbol.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
        case BUCKET_ID: {  // Creacin de la carretera
		    tz = ty = 0;
            tx = -27;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por v�rtice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/cubo.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
        case PALMERAS_ID: {  // Creacin de la carretera
		    tz = ty = 0;
            tx = -27;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por v�rtice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/palmeras.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
        case BANCO_ID: {  // Creacin de la carretera
		    tz = ty = 0;
            tx = -27;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por v�rtice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/banco.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
        case FLOTADOR_ID: {  // Creacin de la carretera
		    tz = ty = 0;
            tx = -27;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por v�rtice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/flotador.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
	} // switch
}

void __fastcall TPrimitiva::Render(int seleccion, bool reflejo)
{
    glm::mat4   modelMatrix;
    glm::mat4   modelViewMatrix;
    if (escena.aUVLocation >= 0 && modelo0 != NULL)
        glVertexAttribPointer(escena.aUVLocation, UV_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+6);

    switch (tipo) {

        case CARRETERA_ID: {
            if (escena.show_road) {
                // C�lculo de la ModelView
                modelMatrix     = glm::mat4(1.0f);
                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotaci�n alrededor del eje y en radianes
                 // matriz identidad
                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Env�a nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la carretera
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los v�rtices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);
                if (escena.aUVLocation >= 0)
                    glVertexAttribPointer(escena.aUVLocation, UV_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+6);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);

                // Pintar las l�neas
                glUniform4fv(escena.uColorLocation, 1, colores[1]);
                //                   Asociamos los v�rtices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo1);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo1+3);
                if (escena.aUVLocation >= 0)
                    glVertexAttribPointer(escena.aUVLocation, UV_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo1+6);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices1);


            }
            break;
        } // case CARRETERA_ID:
        case EDIFICIO_ID: {
            if (escena.show_road) {
                // C�lculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotaci�n alrededor del eje y en radianes

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Env�a nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la carretera
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los v�rtices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case CARRETERA_ID:
        case FLOTADOR_ID: {
            if (escena.show_road) {
                modelMatrix = glm::mat4(1.0f);

                // 1. Posición
                modelMatrix = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));

                // 2. Rotaciones completas (X, Y, Z)
                modelMatrix = glm::rotate(modelMatrix, (float) glm::radians(rx), glm::vec3(1,0,0)); // Eje X (Inclinación)
                modelMatrix = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // Eje Y (Giro)
                modelMatrix = glm::rotate(modelMatrix, (float) glm::radians(rz), glm::vec3(0,0,1)); // Eje Z (Inclinación lateral)

                // 3. Escalado
                modelMatrix = glm::scale(modelMatrix, glm::vec3(sx, sy, sz));

                // 4. Calcular y enviar matriz al Shader
                modelViewMatrix = escena.viewMatrix * modelMatrix;
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // 5. Dibujar
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        }
        case ARBOL_ID: {
            if (escena.show_road) {
                // C�lculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotaci�n alrededor del eje y en radianes

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Env�a nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la carretera
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los v�rtices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case CARRETERA_ID:
        case ALGA_ID: {
            if (escena.show_road) {
                // C�lculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotaci�n alrededor del eje y en radianes

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Env�a nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la carretera
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los v�rtices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case CARRETERA_ID:
        case ANCLA_ID: {
            if (escena.show_road) {
                // C�lculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotaci�n alrededor del eje y en radianes
                modelMatrix     = glm::scale(modelMatrix, glm::vec3(sx, sy, sz));
                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Env�a nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la carretera
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los v�rtices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case CARRETERA_ID:
        case BANCO_ID: {
            if (escena.show_road) {
                // CClculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotaci�n alrededor del eje y en radianes

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(rx), glm::vec3(1,0,0)); // Eje X
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // Eje Y
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(rz), glm::vec3(0,0,1)); // Eje Z
                // Env�a nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la carretera
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los v�rtices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case CARRETERA_ID:
        case PINA_ID: {
            if (escena.show_road) {
                // C�lculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotaci�n alrededor del eje y en radianes

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Env�a nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la carretera
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los v�rtices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case CARRETERA_ID:
        case PALMERAS_ID: {
            if (escena.show_road) {
                modelMatrix = glm::mat4(1.0f);

                // 1. Posición
                modelMatrix = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));

                // 2. Rotaciones completas (X, Y, Z)
                modelMatrix = glm::rotate(modelMatrix, (float) glm::radians(rx), glm::vec3(1,0,0)); // Eje X (Inclinación)
                modelMatrix = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // Eje Y (Giro)
                modelMatrix = glm::rotate(modelMatrix, (float) glm::radians(rz), glm::vec3(0,0,1)); // Eje Z (Inclinación lateral)

                // 3. Escalado
                modelMatrix = glm::scale(modelMatrix, glm::vec3(sx, sy, sz));

                // 4. Calcular y enviar matriz al Shader
                modelViewMatrix = escena.viewMatrix * modelMatrix;
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // 5. Dibujar
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case CARRETERA_ID:
        case BUCKET_ID: {
            if (escena.show_road) {
                // CClculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotaci�n alrededor del eje y en radianes

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Env�a nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la carretera
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los v�rtices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        }
        case CALAMARDO_ID: {
            if (escena.show_road) {
                // CClculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotaci�n alrededor del eje y en radianes

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Env�a nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la carretera
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los v�rtices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        }
        case PATRICIO_ID: {
            if (escena.show_road) {
                // CClculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotaci�n alrededor del eje y en radianes

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Env�a nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la carretera
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los v�rtices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        }
        case CRUSTACEO_ID: {
            if (escena.show_road) {
                // CClculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotaci�n alrededor del eje y en radianes

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Env�a nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la carretera
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los v�rtices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        }
        case SUELO_ID: {
            if (escena.show_road) {
                // CClculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotaci�n alrededor del eje y en radianes

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Env�a nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la carretera
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los v�rtices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        }
        case COCHE_ID: {
            if (escena.show_car) {
                glUniform4fv(escena.uColorLocation, 1, (const GLfloat *) colores[0]);
                // Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);
                if (escena.aUVLocation >= 0)
                    glVertexAttribPointer(escena.aUVLocation, UV_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+6);

                // Cálculo de la matriz modelo de la carrocería
                modelMatrix     = glm::mat4(1.0f); // matriz identidad
                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(heading), glm::vec3(0,1,0));

                modelViewMatrix = escena.viewMatrix * modelMatrix;

                // Envía nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }

            if (escena.show_wheels)
            {
                glUniform4fv(escena.uColorLocation, 1, (const GLfloat *) colores[1]);
                // Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo1);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo1+3);
                if (escena.aUVLocation >= 0)
                    glVertexAttribPointer(escena.aUVLocation, UV_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo1+6);

                // Ajustes de posición para las 4 ruedas respecto al centro del coche:
                float ancho  = 0.7f;  // Distancia lateral izquierda/derecha (X)
                float altura = 0.0f;  // Altura del eje para que no queden bajo tierra (Y)
                float largo  = 0.8f;  // Distancia delante/atrás (Z)

                // 1. RUEDA Delantera Izquierda
                modelMatrix     = glm::mat4(1.0f);
                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(heading), glm::vec3(0,1,0));
                modelMatrix     = glm::translate(modelMatrix, glm::vec3(ancho, altura, largo));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(steering), glm::vec3(0,1,0));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(90.0f), glm::vec3(0,1,0));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(rr), glm::vec3(0,0,1));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(180.0), glm::vec3(0,0,1));
                modelViewMatrix = escena.viewMatrix * modelMatrix;
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);
                glDrawArrays(GL_TRIANGLES, 0, num_vertices1);

                // 2. RUEDA Delantera Derecha
                modelMatrix     = glm::mat4(1.0f);
                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(heading), glm::vec3(0,1,0));
                modelMatrix     = glm::translate(modelMatrix, glm::vec3(-ancho, altura, largo));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(steering), glm::vec3(0,1,0));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(90.0f), glm::vec3(0,1,0));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(rr), glm::vec3(0,0,1));
                modelViewMatrix = escena.viewMatrix * modelMatrix;
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);
                glDrawArrays(GL_TRIANGLES, 0, num_vertices1);

                // 3. RUEDA Trasera Izquierda
                modelMatrix     = glm::mat4(1.0f);
                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(heading), glm::vec3(0,1,0));
                modelMatrix     = glm::translate(modelMatrix, glm::vec3(ancho, altura, -largo));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(90.0f), glm::vec3(0,1,0));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(rr), glm::vec3(0,0,1));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(180.0), glm::vec3(0,0,1));
                modelViewMatrix = escena.viewMatrix * modelMatrix;
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);
                glDrawArrays(GL_TRIANGLES, 0, num_vertices1);

                // 4. RUEDA Trasera Derecha
                modelMatrix     = glm::mat4(1.0f);
                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(heading), glm::vec3(0,1,0));
                modelMatrix     = glm::translate(modelMatrix, glm::vec3(-ancho, altura, -largo));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(90.0f), glm::vec3(0,1,0));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(rr), glm::vec3(0,0,1));
                modelViewMatrix = escena.viewMatrix * modelMatrix;
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);
                glDrawArrays(GL_TRIANGLES, 0, num_vertices1);
            }
            break;
        } // case COCHE_ID:
    } // switch

}

//************************************************************** Clase TEscena

TEscena::TEscena() {

    seleccion = 1;
    num_objects = 0;
    num_cars = 0;

    show_car = 1;
    show_wheels = 1;
    show_road = 1;

    // live variables usadas por GLUI en TGui
    wireframe = 0;
    z_buffer = 1;
    culling = 0;
    front_winding = 1;
    visual_mode = 0;
    shading_mode = 2;
    material_mode = 0;
    texture_enabled = 1;
    camera_mode = CAMERA_MANUAL;
    view_mode = VIEW_PERSPECTIVE_FRONT;
    oblique_angle = 30.0f;
    oblique_reduction = 0.5f;
    ambient_intensity = 0.3f;
    light2_intensity = 0.8f;
    light2_position[0] = 0.0f;
    light2_position[1] = 12.0f;
    light2_position[2] = 0.0f;
    light2_position[3] = 1.0f;

    scale = 100.0;
    xy_aspect = 1;
    last_x = 0;
    last_y = 0;

    memcpy(view_position, view_position_c, 3*sizeof(float));
    memcpy(view_rotate, view_rotate_c, 16*sizeof(float));

    memcpy(light0_ambient, light0_ambient_c, 4*sizeof(float));

    memcpy(light0_ambient, light0_ambient_c, 4*sizeof(float));
    memcpy(light0_diffuse, light0_diffuse_c, 4*sizeof(float));
    memcpy(light0_specular, light0_specular_c, 4*sizeof(float));
    memcpy(light0_position, light0_position_c, 4*sizeof(float));

    memcpy(light1_ambient, light1_ambient_c, 4*sizeof(float));
    memcpy(light1_diffuse, light1_diffuse_c, 4*sizeof(float));
    memcpy(light1_specular, light1_specular_c, 4*sizeof(float));
    memcpy(light1_position, light1_position_c, 4*sizeof(float));

    memcpy(mat_ambient, mat_ambient_c, 4*sizeof(float));
    memcpy(mat_diffuse, mat_diffuse_c, 4*sizeof(float));
    memcpy(mat_specular, mat_specular_c, 4*sizeof(float));
    memcpy(mat_shininess, mat_shininess_c, 1*sizeof(float));
}

void __fastcall TEscena::InitGL()
{
    int tx, ty, tw, th;

    // Habilita el z_buffer
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    // Inicializaci�n de GLEW
    std::cout << "Inicializando GLEW" << std::endl << std::endl;
    if(glewInit() != GLEW_OK)
        throw std::runtime_error("glewInit failed");

    // print out some info about the graphics drivers
    std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "GLSL version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;
    std::cout << "Vendedor: " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;

    // Carga de los Shaders
    std::cout << std::endl << "Cargando Shaders" << std::endl;

    Shader shader;

    std::vector<GLuint> shaders;
    shaders.push_back(shader.LoadShader("../../Shaders/FlatVertex.glsl", GL_VERTEX_SHADER));
    shaders.push_back(shader.LoadShader("../../Shaders/FlatFragment.glsl", GL_FRAGMENT_SHADER));
    flatShaderProgram = new Program(shaders);

    shaders.clear();
    shaders.push_back(shader.LoadShader("../../Shaders/GouraudVertex.glsl", GL_VERTEX_SHADER));
    shaders.push_back(shader.LoadShader("../../Shaders/GouraudFragment.glsl", GL_FRAGMENT_SHADER));
    gouraudShaderProgram = new Program(shaders);

    shaders.clear();
    shaders.push_back(shader.LoadShader("../../Shaders/PhongVertex.glsl", GL_VERTEX_SHADER));
    shaders.push_back(shader.LoadShader("../../Shaders/PhongFragment.glsl", GL_FRAGMENT_SHADER));
    phongShaderProgram = new Program(shaders);

    UpdateShaderProgram();

    //std::cout << "Shader Program: " << shaderProgram->ReturnProgramID() << std::endl;

    glUseProgram(shaderProgram->ReturnProgramID());
    //glValidateProgram(shaderProgram->ReturnProgramID());

    aPositionLocation=glGetAttribLocation(shaderProgram->ReturnProgramID(), A_POSITION);
    aNormalLocation=glGetAttribLocation(shaderProgram->ReturnProgramID(), A_NORMAL);
    aUVLocation=glGetAttribLocation(shaderProgram->ReturnProgramID(), A_UV);

    uProjectionMatrixLocation=glGetUniformLocation(shaderProgram->ReturnProgramID(), U_PROJECTIONMATRIX);
    uMVMatrixLocation=glGetUniformLocation(shaderProgram->ReturnProgramID(), U_MVMATRIX);
    uVMatrixLocation=glGetUniformLocation(shaderProgram->ReturnProgramID(), U_VMATRIX);
    uColorLocation=glGetUniformLocation(shaderProgram->ReturnProgramID(), U_COLOR);
    uLuz0Location=glGetUniformLocation(shaderProgram->ReturnProgramID(), U_LUZ0);

    /*
    std::cout << "a_Position Location: " << aPositionLocation << std::endl;
    std::cout << "a_Normal Location: " << aNormalLocation << std::endl;

    std::cout << "u_ProjectionMatrix Location: " << uProjectionMatrixLocation << std::endl;
    std::cout << "u_MVMatrix Location: " << uMVMatrixLocation << std::endl;
    std::cout << "u_VMatrix Location: " << uVMatrixLocation << std::endl;
    std::cout << "u_Color Location: " << uColorLocation << std::endl;
    std::cout << "u_Luz0 Location: " << uLuz0Location << std::endl;
    */

    // Habilitamos el paso de attributes
    glEnableVertexAttribArray(aPositionLocation);
    glEnableVertexAttribArray(aNormalLocation);
    if (aUVLocation >= 0)
        glEnableVertexAttribArray(aUVLocation);

    glGenTextures(1, &texture_id);
    glBindTexture(GL_TEXTURE_2D, texture_id);
    unsigned char checker[32 * 32 * 3];
    for (int y = 0; y < 32; ++y)
        for (int x = 0; x < 32; ++x) {
            int i = (y * 32 + x) * 3;
            bool on = ((x / 4 + y / 4) & 1) != 0;
            checker[i] = on ? 220 : 70;
            checker[i + 1] = on ? 220 : 70;
            checker[i + 2] = on ? 220 : 200;
        }
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 32, 32, 0, GL_RGB, GL_UNSIGNED_BYTE, checker);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // Estableciendo la matriz de proyecci�n perspectiva
    GLUI_Master.get_viewport_area( &tx, &ty, &tw, &th );
    xy_aspect = (float)tw / (float)th;
    projectionMatrix = glm::perspective(45.0f, xy_aspect, 0.1f, 1000.0f);
    glUniformMatrix4fv(uProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
}

void __fastcall TEscena::UpdateShaderProgram()
{
    if (shading_mode == 0)
        shaderProgram = flatShaderProgram;
    else if (shading_mode == 1)
        shaderProgram = gouraudShaderProgram;
    else
        shaderProgram = phongShaderProgram;

    glUseProgram(shaderProgram->ReturnProgramID());
    aPositionLocation=glGetAttribLocation(shaderProgram->ReturnProgramID(), A_POSITION);
    aNormalLocation=glGetAttribLocation(shaderProgram->ReturnProgramID(), A_NORMAL);
    aUVLocation=glGetAttribLocation(shaderProgram->ReturnProgramID(), A_UV);
    uProjectionMatrixLocation=glGetUniformLocation(shaderProgram->ReturnProgramID(), U_PROJECTIONMATRIX);
    uMVMatrixLocation=glGetUniformLocation(shaderProgram->ReturnProgramID(), U_MVMATRIX);
    uVMatrixLocation=glGetUniformLocation(shaderProgram->ReturnProgramID(), U_VMATRIX);
    uColorLocation=glGetUniformLocation(shaderProgram->ReturnProgramID(), U_COLOR);
    uLuz0Location=-1;

    if (aPositionLocation >= 0) glEnableVertexAttribArray(aPositionLocation);
    if (aNormalLocation >= 0) glEnableVertexAttribArray(aNormalLocation);
    if (aUVLocation >= 0) glEnableVertexAttribArray(aUVLocation);
}

void __fastcall TEscena::UpdateViewProjection()
{
    glm::mat4 rotateMatrix = glm::make_mat4(view_rotate);

    if (camera_mode == CAMERA_FOLLOW) {
        TPrimitiva *car = GetCar(seleccion);
        if (!car)
            car = GetCar(1);
        if (car) {
            float radians = glm::radians(car->heading);
            glm::vec3 target(car->tx, car->ty + 1.0f, car->tz);
            glm::vec3 behind(-sinf(radians) * 8.0f, 4.0f, -cosf(radians) * 8.0f);
            viewMatrix = glm::lookAt(target + behind, target, glm::vec3(0,1,0));
        } else {
            camera_mode = CAMERA_MANUAL;
        }
    } else if (camera_mode == CAMERA_AERIAL) {
        TPrimitiva *car = GetCar(seleccion);
        if (!car)
            car = GetCar(1);
        glm::vec3 target = car ? glm::vec3(car->tx, car->ty, car->tz) : glm::vec3(0,0,0);
        viewMatrix = glm::lookAt(target + glm::vec3(0,14,0.01f), target, glm::vec3(0,0,-1));
    } else {
        viewMatrix = glm::mat4(1.0f);
        viewMatrix = glm::translate(viewMatrix, glm::vec3(view_position[0], view_position[1], view_position[2]));
        viewMatrix = viewMatrix * rotateMatrix;
        viewMatrix = glm::scale(viewMatrix, glm::vec3(scale/100.0f, scale/100.0f, scale/100.0f));
    }

    float aspect = xy_aspect > 0.0f ? xy_aspect : 1.0f;
    if (view_mode <= VIEW_PERSPECTIVE_3POINT) {
        if (camera_mode == CAMERA_MANUAL) {
            if (view_mode == VIEW_PERSPECTIVE_FRONT)
                viewMatrix = glm::lookAt(glm::vec3(0,4,18), glm::vec3(0,2,0), glm::vec3(0,1,0));
            else if (view_mode == VIEW_PERSPECTIVE_2POINT)
                viewMatrix = glm::lookAt(glm::vec3(14,7,18), glm::vec3(0,2,0), glm::vec3(0,1,0));
            else
                viewMatrix = glm::lookAt(glm::vec3(12,12,18), glm::vec3(0,2,0), glm::vec3(0,1,0));
        }
        projectionMatrix = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 1000.0f);
    } else if (view_mode == VIEW_ORTHO_TOP) {
        if (camera_mode == CAMERA_MANUAL)
            viewMatrix = glm::lookAt(glm::vec3(0,30,0.01f), glm::vec3(0,0,0), glm::vec3(0,0,-1));
        projectionMatrix = glm::ortho(-15.0f*aspect,15.0f*aspect,-15.0f,15.0f,-100.0f,100.0f);
    } else if (view_mode == VIEW_ORTHO_FRONT) {
        if (camera_mode == CAMERA_MANUAL)
            viewMatrix = glm::lookAt(glm::vec3(0,2,30), glm::vec3(0,2,0), glm::vec3(0,1,0));
        projectionMatrix = glm::ortho(-15.0f*aspect,15.0f*aspect,-15.0f,15.0f,-100.0f,100.0f);
    } else if (view_mode == VIEW_ORTHO_SIDE) {
        if (camera_mode == CAMERA_MANUAL)
            viewMatrix = glm::lookAt(glm::vec3(30,2,0), glm::vec3(0,2,0), glm::vec3(0,1,0));
        projectionMatrix = glm::ortho(-15.0f*aspect,15.0f*aspect,-15.0f,15.0f,-100.0f,100.0f);
    } else if (view_mode >= VIEW_AXO_ISOMETRIC && view_mode <= VIEW_AXO_TRIMETRIC) {
        glm::vec3 eye = glm::vec3(18,18,18);
        if (view_mode == VIEW_AXO_DIMETRIC) eye = glm::vec3(24,12,18);
        if (view_mode == VIEW_AXO_TRIMETRIC) eye = glm::vec3(26,10,14);
        if (camera_mode == CAMERA_MANUAL)
            viewMatrix = glm::lookAt(eye, glm::vec3(0,2,0), glm::vec3(0,1,0));
        projectionMatrix = glm::ortho(-20.0f*aspect,20.0f*aspect,-20.0f,20.0f,-100.0f,100.0f);
    } else {
        if (camera_mode == CAMERA_MANUAL)
            viewMatrix = glm::lookAt(glm::vec3(18,12,22), glm::vec3(0,2,0), glm::vec3(0,1,0));
        glm::mat4 ortho = glm::ortho(-18.0f*aspect,18.0f*aspect,-18.0f,18.0f,-100.0f,100.0f);
        glm::mat4 shear(1.0f);
        float angle = glm::radians(oblique_angle);
        if (view_mode == VIEW_OBLIQUE_CABINET) {
            shear[0][2] = -0.5f * cos(angle);
            shear[1][2] = -0.5f * sin(angle);
        } else if (view_mode == VIEW_OBLIQUE_CAVALIER) {
            shear[0][2] = -cos(angle);
            shear[1][2] = -sin(angle);
        } else {
            shear[0][2] = -oblique_reduction * cos(angle);
            shear[1][2] = -oblique_reduction * sin(angle);
        }
        projectionMatrix = ortho * shear;
    }
}


/************************** TEscena::AddCar(TPrimitiva *car) *****************/

void __fastcall TEscena::AddCar(TPrimitiva *car)
{
    cars[num_cars] = car;
    num_cars++;
}

/******************** TEscena::AddObject(TPrimitiva *object) *****************/

void __fastcall TEscena::AddObject(TPrimitiva *object)
{
    objects[num_objects] = object;
    num_objects++;
}

/******************** TPrimitiva *TEscena::GetCar(int id) ********************/

TPrimitiva __fastcall *TEscena::GetCar(int id)
{
    TPrimitiva *p=NULL;

    for (int i=0; i<num_cars; i++)
    {
        if (cars[i]->ID==id)
        {
            p = cars[i];
        }

    }
    return(p);
}

/******************** TEscena::RenderCars() **********************************/

void __fastcall TEscena::RenderCars(bool reflejo) {

    for (int i=0; i<num_cars; i++)
    {
        cars[i]->Render(seleccion, reflejo);
    }
}

/******************** TEscena::RenderCars() **********************************/

void __fastcall TEscena::RenderObjects(bool reflejo) {

    for (int i=0; i<num_objects; i++)
    {
        objects[i]->Render(seleccion, reflejo);
    }
}

/***************************************** TEscena::Render() *****************/

void __fastcall TEscena::Render()
{
    glClearColor(0.0, 0.7, 0.9, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

    if (z_buffer) glEnable(GL_DEPTH_TEST); else glDisable(GL_DEPTH_TEST);
    if (culling) glEnable(GL_CULL_FACE); else glDisable(GL_CULL_FACE);
    glFrontFace(front_winding ? GL_CCW : GL_CW);
    glPolygonMode(GL_FRONT_AND_BACK,
        visual_mode == 1 ? GL_LINE : (visual_mode == 2 ? GL_POINT : GL_FILL));

    UpdateShaderProgram();
    UpdateViewProjection();
    glUniformMatrix4fv(uProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(uVMatrixLocation, 1, GL_FALSE, glm::value_ptr(viewMatrix));

    GLuint pid = shaderProgram->ReturnProgramID();
    GLint loc;
    loc = glGetUniformLocation(pid, "u_AmbientIntensity");
    if (loc >= 0) glUniform1f(loc, ambient_intensity);
    loc = glGetUniformLocation(pid, "u_LightPosition");
    if (loc >= 0) {
        float positions[9] = {
            light0_position[0], light0_position[1], light0_position[2],
            light1_position[0], light1_position[1], light1_position[2],
            light2_position[0], light2_position[1], light2_position[2]};
        glUniform3fv(loc, 3, positions);
    }
    loc = glGetUniformLocation(pid, "u_LightIntensity");
    if (loc >= 0) {
        float intensities[3] = {
            gui.light0_intensity, gui.light1_intensity, light2_intensity};
        glUniform3fv(loc, 1, intensities);
    }
    loc = glGetUniformLocation(pid, "u_LightEnabled");
    if (loc >= 0) {
        int enabled[3] = {gui.light0_enabled, gui.light1_enabled, 1};
        glUniform1iv(loc, 3, enabled);
    }

    float ambient[3] = {0.15f,0.15f,0.15f};
    float diffuse[3] = {0.8f,0.8f,0.8f};
    float specular[3] = {0.2f,0.2f,0.2f};
    float shininess = 32.0f;
    if (material_mode == 1) {
        ambient[0]=0.0215f; ambient[1]=0.1745f; ambient[2]=0.0215f;
        diffuse[0]=0.07568f; diffuse[1]=0.61424f; diffuse[2]=0.07568f;
        specular[0]=0.633f; specular[1]=0.727811f; specular[2]=0.633f; shininess=76.8f;
    } else if (material_mode == 2) {
        ambient[0]=0.25f; ambient[1]=0.25f; ambient[2]=0.25f;
        diffuse[0]=0.4f; diffuse[1]=0.4f; diffuse[2]=0.4f;
        specular[0]=0.774597f; specular[1]=0.774597f; specular[2]=0.774597f; shininess=76.8f;
    }
    loc = glGetUniformLocation(pid, "u_MaterialAmbient"); if (loc >= 0) glUniform3fv(loc,1,ambient);
    loc = glGetUniformLocation(pid, "u_MaterialDiffuse"); if (loc >= 0) glUniform3fv(loc,1,diffuse);
    loc = glGetUniformLocation(pid, "u_MaterialSpecular"); if (loc >= 0) glUniform3fv(loc,1,specular);
    loc = glGetUniformLocation(pid, "u_MaterialShininess"); if (loc >= 0) glUniform1f(loc,shininess);
    loc = glGetUniformLocation(pid, "u_TextureEnabled"); if (loc >= 0) glUniform1i(loc,texture_enabled);
    loc = glGetUniformLocation(pid, "u_Texture"); if (loc >= 0) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture_id);
        glUniform1i(loc,0);
    }

    // Dibujar carretera y objetos
    RenderObjects(seleccion);

    // Dibujar coches
    RenderCars(seleccion);

    TPrimitiva *selected = GetCar(seleccion);
    if (selected) {
        GLuint pid = shaderProgram->ReturnProgramID();
        glUseProgram(0);
        glDisable(GL_CULL_FACE);
        glDisable(GL_DEPTH_TEST);
        glLineWidth(4.0f);
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadMatrixf(glm::value_ptr(projectionMatrix));
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadMatrixf(glm::value_ptr(viewMatrix));
        glColor3f(1.0f, 1.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 32; ++i) {
            float a = 2.0f * 3.14159265f * i / 32.0f;
            glVertex3f(selected->tx + cosf(a)*1.8f, selected->ty - 0.45f,
                       selected->tz + sinf(a)*1.8f);
        }
        glEnd();
        glPopMatrix();
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        if (z_buffer) glEnable(GL_DEPTH_TEST);
        if (culling) glEnable(GL_CULL_FACE);
        glUseProgram(pid);
    }

    glutSwapBuffers();
}

// Selecciona un objeto a trav�s del rat�n
void __fastcall TEscena::Pick3D(int mouse_x, int mouse_y)
{
    int x, y, ancho, alto;
    GLUI_Master.get_viewport_area(&x, &y, &ancho, &alto);
    if (ancho <= 0 || alto <= 0 ||
        mouse_x < x || mouse_x >= x + ancho || mouse_y < y || mouse_y >= y + alto)
        return;

    float ndcX = 2.0f * (mouse_x - x + 0.5f) / ancho - 1.0f;
    float ndcY = 1.0f - 2.0f * (mouse_y - y + 0.5f) / alto;
    glm::mat4 inverseViewProjection = glm::inverse(projectionMatrix * viewMatrix);
    glm::vec4 nearPoint = inverseViewProjection * glm::vec4(ndcX, ndcY, -1.0f, 1.0f);
    glm::vec4 farPoint = inverseViewProjection * glm::vec4(ndcX, ndcY, 1.0f, 1.0f);
    if (fabsf(nearPoint.w) < 1e-6f || fabsf(farPoint.w) < 1e-6f)
        return;

    glm::vec3 rayOrigin = glm::vec3(nearPoint) / nearPoint.w;
    glm::vec3 rayDirection = glm::normalize(glm::vec3(farPoint) / farPoint.w - rayOrigin);
    float closestDistance = 1e30f;
    int pickedCar = 0;

    for (int i = 0; i < num_cars; ++i) {
        glm::vec3 toCar(cars[i]->tx - rayOrigin.x,
                        cars[i]->ty + 0.8f - rayOrigin.y,
                        cars[i]->tz - rayOrigin.z);
        float distanceAlongRay = glm::dot(toCar, rayDirection);
        if (distanceAlongRay < 0.0f)
            continue;

        float distanceSquared = glm::dot(toCar, toCar) -
                                distanceAlongRay * distanceAlongRay;
        const float pickRadius = 2.2f;
        if (distanceSquared > pickRadius * pickRadius)
            continue;

        float hitDistance = distanceAlongRay -
                            sqrtf(pickRadius * pickRadius - distanceSquared);
        if (hitDistance < 0.0f)
            hitDistance = distanceAlongRay +
                          sqrtf(pickRadius * pickRadius - distanceSquared);
        if (hitDistance >= 0.0f && hitDistance < closestDistance) {
            closestDistance = hitDistance;
            pickedCar = cars[i]->ID;
        }
    }

    seleccion = pickedCar;
    gui.sel = seleccion;
    TPrimitiva *selected = GetCar(seleccion);
    if (selected)
        memcpy(gui.car_color, selected->colores[0], 3*sizeof(float));
    GLUI_Master.sync_live_all();
    glutPostRedisplay();
}

// Crea todo el escenario
//TOOOOOT
void __fastcall TEscena::CrearEscenario()
{
    TPrimitiva *road1 = new TPrimitiva(CARRETERA_ID, CARRETERA_ID);
    TPrimitiva *road2 = new TPrimitiva(CARRETERA_ID, CARRETERA_ID);
    TPrimitiva *car1 = new TPrimitiva(1, COCHE_ID);
    TPrimitiva *car2 = new TPrimitiva(2, COCHE_ID);
    TPrimitiva *edificio1 = new TPrimitiva(EDIFICIO_ID, EDIFICIO_ID);
    TPrimitiva *edificio2 = new TPrimitiva(EDIFICIO_ID, EDIFICIO_ID);
    TPrimitiva *pina = new TPrimitiva(PINA_ID, PINA_ID);
    TPrimitiva *suelo = new TPrimitiva(SUELO_ID, SUELO_ID);
    TPrimitiva *calamardo = new TPrimitiva(CALAMARDO_ID, CALAMARDO_ID);
    TPrimitiva *patricio = new TPrimitiva(PATRICIO_ID, PATRICIO_ID);
    TPrimitiva *crustaceo = new TPrimitiva(CRUSTACEO_ID, CRUSTACEO_ID);
    TPrimitiva *bucket = new TPrimitiva(BUCKET_ID, BUCKET_ID);
    TPrimitiva *palmeras = new TPrimitiva(PALMERAS_ID, PALMERAS_ID);
    TPrimitiva *palmeras2 = new TPrimitiva(PALMERAS_ID, PALMERAS_ID);
    TPrimitiva *banco = new TPrimitiva(BANCO_ID, BANCO_ID);
    TPrimitiva *ancla = new TPrimitiva(ANCLA_ID, ANCLA_ID);
    TPrimitiva *ancla2 = new TPrimitiva(ANCLA_ID, ANCLA_ID);
    TPrimitiva *flotador = new TPrimitiva(FLOTADOR_ID, FLOTADOR_ID);
    TPrimitiva *alga = new TPrimitiva(ALGA_ID, ALGA_ID);
    TPrimitiva *arbol = new TPrimitiva(ARBOL_ID, ARBOL_ID);
    TPrimitiva *banco2 = new TPrimitiva(BANCO_ID, BANCO_ID);
    TPrimitiva *banco3 = new TPrimitiva(BANCO_ID, BANCO_ID);




    road2->tx = 0;
    road2->tz = 16;

    car2->colores[0][0] = 0.1;
    car2->colores[0][1] = 0.4;
    car2->colores[0][2] = 0.9;
    car2->colores[0][3] = 1.0;
    car2->tx = 2;
    car2->tz = 3;

    edificio1->colores[0][1]=0.8;

    edificio2->tx=27;
    edificio2->ry=180;
    edificio2->sx=2.0;
    edificio2->colores[0][2]=0.8;

    pina->tx=0;
    pina->ty=0;

    suelo->colores[0][0]=0.6;
    road1->colores[0][1]=0.6;
    suelo->tx = 2;
    calamardo->tx = 0;
    patricio->tx = 0;
    crustaceo->tx = 0;
    bucket->tx = 17;
    bucket->tz = 15;
    palmeras->tx = -20;
    palmeras->tz = 10;
    palmeras->rx=-90.0f;
    palmeras2->tz = -45;
    palmeras2->tx= 10;
    palmeras2->rx=-90.0f;
    palmeras2->rz=-90.0f;
    banco->tx=0;
    ancla->tx=0;
    flotador->tx=-44;
    flotador->rx=-90.0f;
    flotador->rz=-60.0f;
    alga->tx=0;
    arbol->tx=0;
    ancla2->tx=41;
    ancla2->tz=-5;
    ancla2->sx = 1.75f;
    ancla2->sy = 1.75f;
    ancla2->sz = 1.75f;
    banco2->tx=34;
    banco2->tz=0;
    banco3->tx=6;
    banco3->tz=-39;
    banco3->ry = 180.0f;
    car1->ty=0.6;
    car2->ty=0.6;

    // A�adir objetos
    AddObject(road1);
    AddObject(suelo);
    AddObject(pina);
    AddObject(calamardo);
    AddObject(patricio);
    AddObject(crustaceo);
    AddObject(bucket);
    AddObject(palmeras);
    AddObject(palmeras2);
    AddObject(banco);
    AddObject(ancla);
    AddObject(flotador);
    AddObject(alga);
    AddObject(arbol);
    AddObject(ancla2);
    AddObject(banco2);
    AddObject(banco3);
    AddCar(car1);
    AddCar(car2);


}

//************************************************************** Clase TGui

TGui::TGui()
{
    sel = 1;
    enable_panel2 = 1;
    light0_enabled = 1;
    light1_enabled = 1;
    light0_intensity = 0.8;
    light1_intensity = 0.8;
    memcpy(light0_position, light0_position_c, 4*sizeof(float));
    memcpy(light1_position, light1_position_c, 4*sizeof(float));
    ambient_intensity = 0.3f;
    light2_intensity = 0.8f;
    light2_position[0] = 0.0f;
    light2_position[1] = 12.0f;
    light2_position[2] = 0.0f;
    light2_position[3] = 1.0f;
    camera_mode = CAMERA_MANUAL;
    view_mode = VIEW_PERSPECTIVE_FRONT;
    front_winding = 1;
    visual_mode = 0;
    shading_mode = 2;
    material_mode = 0;
    texture_enabled = 1;
    oblique_angle = 30.0f;
    oblique_reduction = 0.5f;
    car_color[0] = 0.8f;
    car_color[1] = 0.5f;
    car_color[2] = 0.0f;
}

void controlCallback(int control)
{
    gui.ControlCallback(control);
}

void __fastcall TGui::Init(int main_window) {

    /****************************************************/
    /*        C�digo con el interfaz Gr�fico GLUI       */
    /****************************************************/
    printf( "GLUI version: %3.2f\n", GLUI_Master.get_version() );

    window_id = main_window;

    /*** Crea a ventana lateral ***/
    glui = GLUI_Master.create_glui_subwindow( window_id, GLUI_SUBWINDOW_RIGHT );

    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );

    // A�ade un panel con texto con el valor de la selecci�n
    GLUI_Panel *panel0 = new GLUI_Panel(glui, "Seleccion");
    GLUI_RadioGroup *radioGroup = new GLUI_RadioGroup(panel0, &sel, SEL_ID, controlCallback);
    glui->add_radiobutton_to_group(radioGroup, "NINGUNO");


    glui->add_radiobutton_to_group(radioGroup, "COCHE 1");
    glui->add_radiobutton_to_group(radioGroup, "COCHE 2");


    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );

    obj_panel = new GLUI_Rollout(glui, "Propiedades", true );

    /***** Control para las propiedades de escena *****/

    new GLUI_Checkbox( obj_panel, "Modo Alambrico", &escena.wireframe, 1, controlCallback );
    glui->add_column_to_panel(obj_panel, true);
    new GLUI_Checkbox( obj_panel, "Culling", &escena.culling, 1, controlCallback );
    new GLUI_Checkbox( obj_panel, "Z Buffer", &escena.z_buffer, 1, controlCallback );

    GLUI_Rollout *view_roll = new GLUI_Rollout(glui, "Camaras y vistas", true);
    GLUI_Panel *camera_panel = new GLUI_Panel(view_roll, "Camara");
    GLUI_RadioGroup *camera_group = new GLUI_RadioGroup(camera_panel, &camera_mode, CAMERA_ID, controlCallback);
    glui->add_radiobutton_to_group(camera_group, "Manual");
    glui->add_radiobutton_to_group(camera_group, "Seguimiento");
    glui->add_radiobutton_to_group(camera_group, "Aerea");

    GLUI_Panel *view_panel = new GLUI_Panel(view_roll, "Proyeccion y vista");
    GLUI_RadioGroup *view_group = new GLUI_RadioGroup(view_panel, &view_mode, VIEW_ID, controlCallback);
    glui->add_radiobutton_to_group(view_group, "Perspectiva frontal");
    glui->add_radiobutton_to_group(view_group, "Perspectiva 2 puntos");
    glui->add_radiobutton_to_group(view_group, "Perspectiva elevada");
    glui->add_radiobutton_to_group(view_group, "Planta");
    glui->add_radiobutton_to_group(view_group, "Alzado");
    glui->add_radiobutton_to_group(view_group, "Perfil");
    glui->add_radiobutton_to_group(view_group, "Isometrica");
    glui->add_radiobutton_to_group(view_group, "Dimetrica");
    glui->add_radiobutton_to_group(view_group, "Trimetrica");
    glui->add_radiobutton_to_group(view_group, "Cabinet");
    glui->add_radiobutton_to_group(view_group, "Caballera");
    glui->add_radiobutton_to_group(view_group, "Oblicua general");
    GLUI_Scrollbar *angle_scroll = new GLUI_Scrollbar(view_panel, "Angulo oblicuo", GLUI_SCROLL_HORIZONTAL,
                       &oblique_angle, OBLIQUE_ID, controlCallback);
    angle_scroll->set_float_limits(-89.0,89.0);
    GLUI_Scrollbar *reduction_scroll = new GLUI_Scrollbar(view_panel, "Reduccion", GLUI_SCROLL_HORIZONTAL,
                       &oblique_reduction, OBLIQUE_ID, controlCallback);
    reduction_scroll->set_float_limits(0.1,1.0);

    GLUI_Rollout *render_roll = new GLUI_Rollout(glui, "Representacion", true);
    GLUI_RadioGroup *mode_group = new GLUI_RadioGroup(render_roll, &visual_mode, VISUAL_ID, controlCallback);
    glui->add_radiobutton_to_group(mode_group, "Solido");
    glui->add_radiobutton_to_group(mode_group, "Alambrico");
    glui->add_radiobutton_to_group(mode_group, "Puntos");
    GLUI_RadioGroup *winding_group = new GLUI_RadioGroup(render_roll, &front_winding, WINDING_ID, controlCallback);
    glui->add_radiobutton_to_group(winding_group, "CCW frontal");
    glui->add_radiobutton_to_group(winding_group, "CW frontal");

    /******** A�ade controles para las luces ********/

    GLUI_Rollout *shader_roll = new GLUI_Rollout(glui, "Sombras y materiales", true);
    GLUI_RadioGroup *shader_group = new GLUI_RadioGroup(shader_roll, &shading_mode, SHADING_ID, controlCallback);
    glui->add_radiobutton_to_group(shader_group, "Plano");
    glui->add_radiobutton_to_group(shader_group, "Gouraud");
    glui->add_radiobutton_to_group(shader_group, "Phong");
    GLUI_RadioGroup *material_group = new GLUI_RadioGroup(shader_roll, &material_mode, MATERIAL_ID, controlCallback);
    glui->add_radiobutton_to_group(material_group, "Material A");
    glui->add_radiobutton_to_group(material_group, "Jade");
    glui->add_radiobutton_to_group(material_group, "Cromo");
    new GLUI_Checkbox(shader_roll, "Textura", &texture_enabled, TEXTURE_ID, controlCallback);
    GLUI_Scrollbar *ambient = new GLUI_Scrollbar(shader_roll, "Ambiental",
                        GLUI_SCROLL_HORIZONTAL, &ambient_intensity, AMBIENT_ID, controlCallback);
    ambient->set_float_limits(0.0,1.0);

    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );

    GLUI_Rollout *roll_lights = new GLUI_Rollout(glui, "Luces", true );

    GLUI_Panel *light0 = new GLUI_Panel( roll_lights, "Luz 1" );
    GLUI_Panel *light1 = new GLUI_Panel( roll_lights, "Luz 2" );
    GLUI_Panel *light2_panel = new GLUI_Panel( roll_lights, "Luz 3" );
    GLUI_Scrollbar *sb;

    GLUI_Spinner *light2_spinner = new GLUI_Spinner(light2_panel, "Intensidad:", &light2_intensity,
                     LIGHT2_INTENSITY_ID, controlCallback);
    light2_spinner->set_float_limits(0.0,1.0);
    sb = new GLUI_Scrollbar(light2_panel, "X", GLUI_SCROLL_HORIZONTAL,
                            &light2_position[0], LIGHT2_POSITION_ID, controlCallback);
    sb->set_float_limits(-100,100);
    sb = new GLUI_Scrollbar(light2_panel, "Y", GLUI_SCROLL_HORIZONTAL,
                            &light2_position[1], LIGHT2_POSITION_ID, controlCallback);
    sb->set_float_limits(-100,100);
    sb = new GLUI_Scrollbar(light2_panel, "Z", GLUI_SCROLL_HORIZONTAL,
                            &light2_position[2], LIGHT2_POSITION_ID, controlCallback);
    sb->set_float_limits(-100,100);

    new GLUI_Checkbox( light0, "Encendida", &light0_enabled, LIGHT0_ENABLED_ID, controlCallback );
    light0_spinner = new GLUI_Spinner( light0, "Intensidad:", &light0_intensity,
                            LIGHT0_INTENSITY_ID, controlCallback );
    light0_spinner->set_float_limits( 0.0, 1.0 );
    sb = new GLUI_Scrollbar( light0, "X",GLUI_SCROLL_HORIZONTAL,
                            &escena.light0_position[0],LIGHT0_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);
    sb = new GLUI_Scrollbar( light0, "Y",GLUI_SCROLL_HORIZONTAL,
                            &escena.light0_position[1],LIGHT0_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);
    sb = new GLUI_Scrollbar( light0, "Z",GLUI_SCROLL_HORIZONTAL,
                            &escena.light0_position[2],LIGHT0_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);

    new GLUI_Checkbox( light1, "Encendida", &light1_enabled, LIGHT1_ENABLED_ID, controlCallback );
    light1_spinner = new GLUI_Spinner( light1, "Intensidad:", &light1_intensity,
                            LIGHT1_INTENSITY_ID, controlCallback );
    light1_spinner->set_float_limits( 0.0, 1.0 );
    sb = new GLUI_Scrollbar( light1, "X",GLUI_SCROLL_HORIZONTAL,
                            &escena.light1_position[0],LIGHT1_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);
    sb = new GLUI_Scrollbar( light1, "Y",GLUI_SCROLL_HORIZONTAL,
                            &escena.light1_position[1],LIGHT1_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);
    sb = new GLUI_Scrollbar( light1, "Z",GLUI_SCROLL_HORIZONTAL,
                            &escena.light1_position[2],LIGHT1_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);


    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );

    /***  Rollout de Opciones ***/
    GLUI_Rollout *options = new GLUI_Rollout(glui, "Opciones", false );
    new GLUI_Checkbox( options, "Dibujar Coche", &escena.show_car );
    new GLUI_Checkbox( options, "Dibujar Ruedas", &escena.show_wheels );
    new GLUI_Checkbox( options, "Dibujar Carretera", &escena.show_road );
    GLUI_Spinner *car_r = new GLUI_Spinner(options, "Color coche R", &car_color[0]);
    car_r->set_float_limits(0.0,1.0);
    GLUI_Spinner *car_g = new GLUI_Spinner(options, "Color coche G", &car_color[1]);
    car_g->set_float_limits(0.0,1.0);
    GLUI_Spinner *car_b = new GLUI_Spinner(options, "Color coche B", &car_color[2]);
    car_b->set_float_limits(0.0,1.0);


    /*** Disable/Enable botones ***/
    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );
    new GLUI_Checkbox( glui, "Permitir Movimiento", &enable_panel2 );
    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );
    new GLUI_Button( glui, "Resetear Posicion", RESET_ID, controlCallback );

    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );

    new GLUI_Separator( glui );

     // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );

    new GLUI_StaticText( glui, "  Autor:" );
    new GLUI_StaticText( glui, "  2012-2022 (C) Juan Antonio Puchol  " );

    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );

    new GLUI_Separator( glui );

    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );

    /****** A 'quit' button *****/
    new GLUI_Button( glui, "Salir", 0,(GLUI_Update_CB)exit );

    // Crea la subventana inferior
    glui2 = GLUI_Master.create_glui_subwindow( window_id, GLUI_SUBWINDOW_BOTTOM );

    /**** Link windows to GLUI, and register idle callback ******/
    glui->set_main_gfx_window( window_id );
    glui2->set_main_gfx_window( window_id );

    view_rot = new GLUI_Rotation(glui2, "Rotacion Escena", escena.view_rotate );
    view_rot->set_spin( 1.0 );
    new GLUI_Column( glui2, false );
    GLUI_Translation *trans_xy = new GLUI_Translation(glui2, "Traslacion Escena XY", GLUI_TRANSLATION_XY, escena.view_position );
    trans_xy->set_speed( .005 );
    new GLUI_Column( glui2, false );
    GLUI_Translation *trans_x =  new GLUI_Translation(glui2, "Traslacion Escena X", GLUI_TRANSLATION_X, escena.view_position );
    trans_x->set_speed( .005 );
    new GLUI_Column( glui2, false );
    GLUI_Translation *trans_y = new GLUI_Translation( glui2, "Traslacion Escena Y", GLUI_TRANSLATION_Y, &escena.view_position[1] );
    trans_y->set_speed( .005 );
    new GLUI_Column( glui2, false );
    GLUI_Translation *trans_z = new GLUI_Translation( glui2, "Traslacion Escena Z", GLUI_TRANSLATION_Z, &escena.scale );
    trans_z->set_speed( .005 );

}

/**************************************** TGui::ControlCallback() *******************/

void __fastcall TGui::ControlCallback( int control )
{
    switch (control) {
        case LIGHT0_ENABLED_ID: {
            if ( light0_enabled )
                light0_spinner->enable();
            else
                light0_spinner->disable();
            break;
        }
        case LIGHT1_ENABLED_ID: {
            if ( light1_enabled )
                light1_spinner->enable();
            else
                light1_spinner->disable();
            break;
        }
        case LIGHT0_INTENSITY_ID: {

            float v[] = {
                escena.light0_diffuse[0],  escena.light0_diffuse[1],
                escena.light0_diffuse[2],  escena.light0_diffuse[3] };

            v[0] *= light0_intensity;
            v[1] *= light0_intensity;
            v[2] *= light0_intensity;
            break;
        }
        case LIGHT1_INTENSITY_ID: {

            float v[] = {
                escena.light1_diffuse[0],  escena.light1_diffuse[1],
                escena.light1_diffuse[2],  escena.light1_diffuse[3] };

            v[0] *= light1_intensity;
            v[1] *= light1_intensity;
            v[2] *= light1_intensity;
            break;
        }
        case ENABLE_ID: {
            glui2->enable();
            break;
        }
        case DISABLE_ID: {
            glui2->disable();
            break;
        }
        case RESET_ID: {
            memcpy(escena.view_position,view_position_c,3*sizeof(float));
            view_rot->reset();
            escena.scale = 100.0;
            break;
        }
        case SEL_ID: {
            escena.seleccion = sel;
            TPrimitiva *selected = escena.GetCar(sel);
            if (selected)
                memcpy(car_color, selected->colores[0], 3*sizeof(float));
            glutPostRedisplay();
            //GLUI_Master.SetFocus(true);
            glutSetWindow( glui->get_glut_window_id() );
            break;
        }
  } // switch
}

/***************************************** TGui::Idle() ***********/

void __fastcall TGui::Idle( void )
{
  /* According to the GLUT specification, the current window is
     undefined during an idle callback.  So we need to explicitly change
     it if necessary */
  if ( glutGetWindow() != window_id )
    glutSetWindow(window_id);

  /*  GLUI_Master.sync_live_all();  -- not needed - nothing to sync in this
                                       application  */
    if (enable_panel2)

        glui2->enable();
    else
        glui2->disable();

    escena.camera_mode = camera_mode;
    escena.view_mode = view_mode;
    escena.front_winding = front_winding;
    escena.visual_mode = visual_mode;
    escena.shading_mode = shading_mode;
    escena.material_mode = material_mode;
    escena.texture_enabled = texture_enabled;
    escena.ambient_intensity = ambient_intensity;
    escena.light2_intensity = light2_intensity;
    escena.oblique_angle = oblique_angle;
    escena.oblique_reduction = oblique_reduction;
    escena.light2_position[0] = light2_position[0];
    escena.light2_position[1] = light2_position[1];
    escena.light2_position[2] = light2_position[2];
    TPrimitiva *selected = escena.GetCar(escena.seleccion);
    if (selected) {
        selected->colores[0][0] = car_color[0];
        selected->colores[0][1] = car_color[1];
        selected->colores[0][2] = car_color[2];
    }

  glutPostRedisplay();
}

/**************************************** TGui::reshape() *************/

void __fastcall TGui::Reshape( int xx, int yy )
{
    int x, y, ancho, alto;
    GLUI_Master.get_viewport_area( &x, &y, &ancho, &alto );
    glViewport( x, y, ancho, alto );

    // !!!!! ATENCI�N: comprobar que alto no sea 0, sino divisi�n por 0 !!!!!!
    escena.xy_aspect = (float)ancho / (float)alto;
    escena.projectionMatrix = glm::perspective(45.0f, escena.xy_aspect, 0.1f, 1000.0f);
    glUniformMatrix4fv(escena.uProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(escena.projectionMatrix));

    //std::cout << "xy aspect: " << escena.xy_aspect << std::endl;

    glutPostRedisplay();
}

/***************************************** gui::motion() **********/

void __fastcall TGui::Motion(int x, int y )
{
    glutPostRedisplay();
}

/***************************************** gui::Mouse() **********/

void __fastcall TGui::Mouse(int button, int button_state, int x, int y )
{
    if (button == GLUT_LEFT_BUTTON && button_state == GLUT_DOWN)
        escena.Pick3D(x, y);
}

