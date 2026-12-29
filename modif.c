#include "ima.h"
#include <limits.h>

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

