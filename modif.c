#include "ima.h"
#include <limits.h>


void vert(Image *im){
  GLubyte *crt,val1,val2;
  int i, nb_pixels;
  nb_pixels = im->sizeX * im->sizeY;
  val1= 0 ;
  val2 = 255;
  for (crt = im->data,i = 0;i < nb_pixels;i++){
    *crt++ = val1;
    *crt++ = val2;
    *crt++ = val1;

  }
}


// Modification d'images
void vert_moy(Image *im);
void vert_uniform(Image *im);
void rouge_origin(Image *im);
void gris_uniforme(Image *im);
void swap_green_red(Image *im);


void vert_moy(Image *im){
  GLubyte *crt = im->data;
  int i, nb_pixels;
  nb_pixels = im->sizeX * im->sizeY;
  for (i = 0;i < nb_pixels;i++){
    int v = (*(crt) + *(crt+1) + *(crt+2)) / 3;
    *crt++ = 0;
    *crt++ = v;
    *crt++ = 0;
  }
}

void vert_uniform(Image *im)
{
  GLubyte *crt = im->data;
  int i, nb_pixels;
  nb_pixels = im->sizeX * im->sizeY;
  for (i = 0;i < nb_pixels;i++){
    int v = ((int) (((*crt)<<1) + (*(crt+1)*5) + *(crt+2))>>3) / 3;
    *crt++ = 0;
    *crt++ = v;
    *crt++ = 0;
  }
}

void gris_uniforme(Image *im)
{
  GLubyte *crt = im->data;
  int i, nb_pixels;
  nb_pixels = im->sizeX * im->sizeY;
  for (i = 0;i < nb_pixels;i++){
    int v = ((int) (((*crt)<<1) + (*(crt+1)*5) + *(crt+2))>>3) / 3;
    *crt++ = v;
    *crt++ = v;
    *crt++ = v;
  }
}

void rouge_origin(Image *im){
  GLubyte *crt = im->data;
  int i, nb_pixels;
  nb_pixels = im->sizeX * im->sizeY;
  for (i = 0;i < nb_pixels;i++){
    crt++;
    *crt++ = 0;
    *crt++ = 0;
  }
}

void swap_green_red(Image *im)
{
  GLubyte *crt = im->data;
  int i, nb_pixels;
  nb_pixels = im->sizeX * im->sizeY;
  for (i = 0;i < nb_pixels;i++){
    int R = *(crt);
    int G = *(crt+1);
    *crt++ = G;
    *crt++ = R;
    *crt++ = 0;
  }
}

// RLE
void split_image(Image *Im, GLubyte *red, GLubyte *green, GLubyte *blue);
void compress_color(GLubyte *color, int len, GLubyte *res); // On fait la compression de color dans un autre tableau
void compress_color2(GLubyte *color, int len, FILE *fichier); // On fait la compression de color dans un fichier
void RLE_compress(Image *im, const char *name);
void decompress_color(GLubyte *color, int len, FILE *file);
void RLE_decompress(FILE *f, Image *img);


void split_image(Image *Im, GLubyte *red, GLubyte *green, GLubyte *blue)
{
  GLubyte *crt = Im->data;
  int i, nb_pixels;
  nb_pixels = Im->sizeX * Im->sizeY;
  for (i = 0;i < nb_pixels;i++)
  {
    red[i] = *crt++;
    green[i] = *crt++;
    blue[i] = *crt++;
  }
}

void compress_color(GLubyte *color, int len, GLubyte *res)
{
  int i = 1;
  int j = 1;
  int k = 0;

  GLubyte current_val = color[0];
  while (i < len)
  {
    if (color[i] != current_val)
    {
      res[k++] = j;
      res[k++] = current_val;
      current_val = color[i];
      j = 0;
    }
    if (j == 256)
    {
      res[k++] = j;
      res[k++] = current_val;
      //current_val = color[i];
      j = 0;
    }
    i++;
    j++;
  }
  printf("%d -> Compressed to %d elements\n", len, k);
}

void compress_color2(GLubyte *color, int len, FILE *fichier)
{
  int i = 0;
  GLubyte j = 1;
  while (i < len)
  {
    GLubyte current_val = color[i];
    while (i+1 < len && color[i+1] == current_val && j < 255)
    {
      i++;
      j++;

    }
    fwrite(&j, sizeof(GLubyte), 1, fichier);
    fwrite(&current_val, sizeof(GLubyte), 1, fichier);
    j = 1;
    i++;
  }
  printf("works!\n");
}

void decompress_color(GLubyte *color, int len, FILE *file)
{

  GLubyte color_value = 0;
  GLubyte j = 0;
  int k = 0;
  int counter = 0;
  int T = 0;

  while (k < len)
  {
    fread(&j, sizeof(GLubyte), 1, file);

    fread(&color_value, sizeof(GLubyte), 1, file);
    if (T == 0)
    {
      printf("%d %d\n", j, color_value);
      T++;
    }
    counter = k;
    while (k < counter+j)
    {
      color[k++] = color_value;
    }

    //printf("%d %d\n", j, color_value);
  }
  printf("elements read: %d\n", k);

}

void RLE_compress(Image *im, const char *name)
{
  int nb_pixels;
  nb_pixels = im->sizeX * im->sizeY;
  GLubyte* red = malloc(sizeof *red * nb_pixels);
  GLubyte* blue = malloc(sizeof *blue * nb_pixels);
  GLubyte* green = malloc(sizeof *green * nb_pixels);
  assert(red);
  assert(green);
  assert(blue);

  FILE* f = fopen(name, "wb");
  if (f==NULL)
  {
    printf("Could not open.\n");
    exit(0);
  }

  fwrite(&im->sizeX, sizeof(int), 1, f);
  fwrite(&im->sizeY, sizeof(int), 1, f);
  split_image(im, red, green, blue);
  compress_color2(red, nb_pixels, f);

  compress_color2(green, nb_pixels, f);
  compress_color2(blue, nb_pixels, f);


  fclose(f);
  free(red);
  free(green);
  free(blue);


}

void RLE_decompress(FILE *f, Image *img)
{
  int nb_pixels;
  int sX, sY;
  fread(&sX, sizeof(int), 1, f);
  fread(&sY, sizeof(int), 1, f);


  nb_pixels = sX * sY;
  GLubyte* red = malloc(sizeof *red * nb_pixels);
  GLubyte* blue = malloc(sizeof *blue * nb_pixels);
  GLubyte* green = malloc(sizeof *green * nb_pixels);
  assert(red);
  assert(green);
  assert(blue);
  decompress_color(red, nb_pixels, f);
  decompress_color(green, nb_pixels, f);
  decompress_color(blue, nb_pixels, f);

  fclose(f);

  GLubyte *crt = img->data;
  for (int i = 0; i<nb_pixels; i++)
  {

    *crt++ = red[i];
    *crt++ = green[i];
    *crt++ = blue[i];
  }

  free(red);
  free(green);
  free(blue);
}


// GLbyte pour upgraded version of RLE

// ---

Color_tab* clut_init(int clut_size)
{

  Color_tab* clut_tab = malloc(sizeof(Color_tab));
  clut_tab->n = 1;
  clut_tab->nb_pixels = clut_size;
  clut_tab->clut = malloc(sizeof *clut_tab->clut * clut_size);
  assert(clut_tab->clut);

  return clut_tab;

}

void clut_free(Color_tab* Clut)
{
  free(Clut->clut);
  free(Clut);
}

int compare_colors(const void *a, const void *b) {
  const Color *ca = a;
  const Color *cb = b;

  if (cb->freq > ca->freq) return 1;
  if (cb->freq < ca->freq) return -1;
  return 0;
}

void clut_populate(Color_tab* Clut, Image* im)
{
  int FOUND = 0;
  GLubyte *crt = im->data;
  Clut->clut[0].r = *(crt);
  Clut->clut[0].g = *(crt+1);
  Clut->clut[0].b = *(crt+2);
  Clut->clut[0].freq = 0;
  for (int i = 0; i<Clut->nb_pixels; i++)
  {
    GLubyte red = *(crt++);
    GLubyte green = *(crt++);
    GLubyte blue = *(crt++);

    for (int j = 0; j < Clut->n; j++)
    {
      if (red == Clut->clut[j].r && green == Clut->clut[j].g && blue == Clut->clut[j].b)
      {
        Clut->clut[j].freq++;
        FOUND = 1;
        break;
      }
    }

    if (FOUND)
    {
      FOUND = 0;
      continue;
    }

    Clut->clut[Clut->n].r = red;
    Clut->clut[Clut->n].g = green;
    Clut->clut[Clut->n].b = blue;
    Clut->clut[Clut->n++].freq = 1;

  }


  qsort(Clut->clut, Clut->n, sizeof (Color), compare_colors);
  Clut->clut = realloc(Clut->clut, sizeof(*Clut->clut)*Clut->n);
}

int ColorToInt ( GLubyte r, GLubyte g, GLubyte b){
  int bits = 8;
  int rgb = 0;
  int nb = 0;
  for ( int i = bits ; i > 0; i --){
    rgb = rgb | ((1& b) <<nb);
    b = b >> 1;
    nb ++;
    rgb = rgb | ((1& r) <<nb) ;
    r = r >> 1;
    nb ++;
    rgb = rgb | ((1& g) <<nb) ;
    g = g >> 1;
    nb ++;
  }
  return rgb ;
}


Color_tab* clut_select_k(Color_tab* Clut, int k)
{
  int FOUND_EXISTING_ELEM = 0;
  int COUNTER = 1;
  Color_tab* Clut_k = clut_init(Clut->n);
  assert(Clut_k);
  Color elem = Clut->clut[0];
  Clut_k->clut[0].r = Clut->clut[0].r;
  Clut_k->clut[0].g = Clut->clut[0].g;
  Clut_k->clut[0].b = Clut->clut[0].b;
  int elem_val = ColorToInt(elem.r, elem.g, elem.b);
  while (COUNTER <= k)
  {
    int FOUND_ELEMENT = 0;

    for (int i = 0; i < Clut->n; i++)
    {
      if (abs(ColorToInt(Clut->clut[i].r, Clut->clut[i].g, Clut->clut[i].b) - elem_val) > 10000000)
      {

        for (int j = 0; j<Clut_k->n; j++)
        {
          if (Clut->clut[i].r == Clut_k->clut[j].r && Clut->clut[i].g == Clut_k->clut[j].g && Clut->clut[i].b == Clut_k->clut[j].b)
          {
            FOUND_EXISTING_ELEM++;
            break;
          }
        }
        if (FOUND_EXISTING_ELEM)
        {
          FOUND_EXISTING_ELEM--;
          continue;
        }
        elem = Clut->clut[i];
        elem_val = ColorToInt(elem.r, elem.g, elem.b);
        Clut_k->clut[Clut_k->n].r = Clut->clut[i].r;
        Clut_k->clut[Clut_k->n].g = Clut->clut[i].g;
        Clut_k->clut[Clut_k->n].b = Clut->clut[i].b;
        COUNTER++;
        FOUND_ELEMENT = 1;
        break;
      }
    }
    if (!FOUND_ELEMENT)
    {
      printf("Did not find an element.\n");
      exit(0);
    }
    if (COUNTER != k)
      Clut_k->n++;
  }
  return Clut_k;

}

void clut_modify_img(Color_tab* Ck, Image* im)
{


  GLubyte *crt = im->data;
  for (int i = 0; i< im->sizeX * im->sizeY; i++)
  {

    int val_to_compare = INT_MAX;
    GLubyte R = *(crt);
    GLubyte G = *(crt+1);
    GLubyte B = *(crt+2);
    Color elem;
    elem.r = R;
    elem.g = G;
    elem.b = B;

    for (int j = 0; j<Ck->n; j++)
    {
      int candidate_elem_value = ColorToInt(Ck->clut[j].r, Ck->clut[j].g, Ck->clut[j].b);
      if (abs(candidate_elem_value - ColorToInt(R, G, B)) < val_to_compare )
      {
        elem = Ck->clut[j];
        val_to_compare = abs(candidate_elem_value - ColorToInt(R, G, B));

      }
    }

    *crt++ = elem.r;
    *crt++ = elem.g;
    *crt++ = elem.b;

  }
}

