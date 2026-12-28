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

void vert(Image *im);
void vert_moy(Image *im);
void vert_uniform(Image *im);
void rouge_origin(Image *im);
void gris_uniforme(Image *im);
void swap_green_red(Image *im);

void split_image(Image *Im, GLubyte *red, GLubyte *green, GLubyte *blue);
void compress_color(GLubyte *color, int len, GLubyte *res); 
void compress_color2(GLubyte *color, int len, FILE *fichier);
void RLE_compress(Image *im, const char *name);
void decompress_color(GLubyte *color, int len, FILE *file);
void RLE_decompress(FILE *f, Image *img);

void upgrade_compress_color(GLubyte *color, int len, FILE* fichier);
void upgrade_RLE_compress(Image *im, const char *name);
void upgrade_decompress_color(GLubyte *color, int len, FILE *file);
void upgrade_RLE_decompress(FILE *f, Image *img);


Color_tab* clut_init(int clut_size);
void clut_free(Color_tab* Clut);
int compare_colors(const void *a, const void *b);
void clut_populate(Color_tab* Clut, Image* im);
int ColorToInt (GLubyte r, GLubyte g, GLubyte b);
Color_tab* clut_select_k(Color_tab* Clut, int k);
void clut_modify_img(Color_tab* Ck, Image* im);


#endif