#ifndef IMA_H
#define IMA_H
#define GL_SILENCE_DEPRECATION
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

/* pour Linux / Mac */
//#include <GL/freeglut.h>
/* eventuellement sous Mac */
#include <GLUT/glut.h>


struct Image {
    unsigned long sizeX;
    unsigned long sizeY;
    GLubyte *data;
};

typedef struct Color {
    GLubyte r ;
    GLubyte g ;
    GLubyte b ;
    unsigned long int freq ;
} Color ;

typedef struct Color_tab
{
    Color* clut;
    int nb_pixels;
    int n;
}Color_tab;

typedef struct Image Image;
typedef unsigned short utab [3][3][3];

int ImageLoad_PPM(char *filename, Image *image);
void imagesave_PPM(char *filename, Image *image);
void upsidedown(Image *im);

Color_tab* clut_init(int clut_size);
void clut_free(Color_tab* Clut);
int compare_colors(const void *a, const void *b);
void clut_populate(Color_tab* Clut, Image* im);
int ColorToInt (GLubyte r, GLubyte g, GLubyte b);
Color_tab* clut_select_k(Color_tab* Clut, int k);
void clut_modify_img(Color_tab* Ck, Image* im);


#endif