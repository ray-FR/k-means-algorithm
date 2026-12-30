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


int* clut_select_k(Color_tab* Clut, int k)
{
  int FOUND_ELEM = 0;
  int* tab_k_ids = malloc (sizeof *tab_k_ids * k);
  assert(tab_k_ids);
  int current_idx = 0;
  while (current_idx != k)
  {
    int potential_choice = rand() % Clut->n;
    int elem_val = ColorToInt(Clut->clut[potential_choice].r, Clut->clut[potential_choice].g, Clut->clut[potential_choice].b);
    for (int i = 0; i<current_idx; i++)
    {
      if (tab_k_ids[i] == potential_choice || abs(ColorToInt(Clut->clut[i].r, Clut->clut[i].g, Clut->clut[i].b) - elem_val) < 10000000)
      {
        FOUND_ELEM++;
        break;
      }
    }
    if (FOUND_ELEM)
      FOUND_ELEM--;
    else
      current_idx++;
  }
  return tab_k_ids;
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

