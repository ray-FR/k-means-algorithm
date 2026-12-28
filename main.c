#include <unistd.h>     
#include <math.h>
#include "ima.h"

Image *image;

#define ESCAPE 27

void Keyboard(unsigned char key, int x, int y)  {
  switch(key){
  case ESCAPE :
    exit(0);                   
    break;
  default:
    fprintf(stderr, "Unused key\n");
  }
}

void Mouse(int button, int state, int x, int y) {
  switch(button){
  case GLUT_LEFT_BUTTON:
    break;
  case GLUT_MIDDLE_BUTTON:
    break;
  case GLUT_RIGHT_BUTTON:
    break;    
  }
  glutPostRedisplay();
}

int Init(char *s) {
  image = (Image *) malloc(sizeof(Image));
  if (image == NULL) {
    fprintf(stderr, "Out of memory\n");
    return(-1);
  }
  if (ImageLoad_PPM(s, image)==-1) 
	return(-1);
  printf("tailles %d %d\n",(int) image->sizeX, (int) image->sizeY);
  glClearColor(0.0, 0.0, 0.0, 0.0);
  glShadeModel(GL_FLAT);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glutReshapeWindow(image->sizeX, image->sizeY);
  
  return (0);
}
int ReInit() {
  /*
  if (ImageLoad_PPM(s, image)==-1) 
	return(-1);
  */
  glClearColor(0.0, 0.0, 0.0, 0.0);
  glShadeModel(GL_FLAT);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glutReshapeWindow(image->sizeX, image->sizeY);
  
  return (0);
}

void Display(void) {
  glClear(GL_COLOR_BUFFER_BIT);
  //GLint w = glutGet(GLUT_WINDOW_WIDTH);
  //GLint h = glutGet(GLUT_WINDOW_HEIGHT);
  glDrawPixels(image->sizeX, image->sizeY, GL_RGB, GL_UNSIGNED_BYTE, 
	       image->data);

  glFlush();
}

void Reshape(int w, int h) {
  glViewport(0, 0, (GLsizei)w, (GLsizei) h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluOrtho2D(0.0, (GLdouble) w, 0.0, (GLdouble)h);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
}

void menuFunc(int item) {
  char s[256];
  switch(item){
  case 0:
    free(image);
    exit(0);
    break;
  case 1:
    printf("Vert \n");
    vert(image);
    Display();
    break;
  case 2:
    printf("Vert moyen \n");
    vert_moy(image);
    Display();
    break;
  case 3:
    printf("Vert uniforme \n");
    vert_uniform(image);
    Display();
    break;
  case 4:
    printf("Gris uniforme \n");
    gris_uniforme(image);
    Display();
    break;
  case 5:
    printf("Rouge origine \n");
    rouge_origin(image);
    Display();
    break;
  case 6:
    printf("Swap G and R \n");
    swap_green_red(image);
    Display();
    break;
    case 7:
    printf("Entrer le nom pour l'image dans cette taille\n");
    scanf("%s", &s[0]);
    imagesave_PPM(s, image);
    break;
  case 8:
    printf("Taille de l image : %d %d\n", (int) image->sizeX, (int) image->sizeY);
    break;

  case 9:
    printf("RLE Compress \n");
    RLE_compress(image, "test.bin");
    break;
  case 10:
    printf("RLE Decompress \n");
    FILE* f = fopen("test.bin", "rb");
    RLE_decompress(f, image);
    break;
  case 11:
    printf("CLUT Populate & fill\n");
    Color_tab* C = clut_init((int) image->sizeX * (int) image->sizeY);
    clut_populate(C, image);
    printf("Done populating, begin Clut k selection.\n\n");
    Color_tab* C_k = clut_select_k(C, 64);
    printf("Done selecting k colors. Begin image modification.\n\n");
    clut_modify_img(C_k, image);
    clut_free(C);
    clut_free(C_k);
    break;
    
  default:
    break;
  }
}

int main(int argc, char **argv) {  

  if (argc<2) {
    fprintf(stderr, "Usage : palette nom_de_fichier\n");
    exit(0);
  }

  glutInit(&argc, argv); 
  glutInitDisplayMode(GLUT_RGB | GLUT_SINGLE);
  glutInitWindowSize(640,480);  
  glutInitWindowPosition(100, 100);  
  glutCreateWindow("VPUP8");  

  Init(argv[1]);

  glutCreateMenu(menuFunc);
  glutAddMenuEntry("Quit", 0);
  glutAddMenuEntry("Vert", 1);
  glutAddMenuEntry("Vert moyen", 2);
  glutAddMenuEntry("Vert uniforme", 3);
  glutAddMenuEntry("Gris uniforme", 4);
  glutAddMenuEntry("Rouge uniforme", 5);
  glutAddMenuEntry("Swap G and R", 6);
  glutAddMenuEntry("Save", 7);
  glutAddMenuEntry("Infos", 8);
  glutAddMenuEntry("RLE compress", 9);
  glutAddMenuEntry("RLE decompress", 10);
  glutAddMenuEntry("CLUT Populate", 11);
  glutAttachMenu(GLUT_LEFT_BUTTON);


  glutDisplayFunc(Display);  
  glutReshapeFunc(Reshape);
  glutKeyboardFunc(Keyboard);
  
  glutMouseFunc(Mouse);

  glutMainLoop();  

  return 1;
}
