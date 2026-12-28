#include <stdio.h>
#include <string.h>
int main(){
    char palabra[50];
    printf("Ingrese la palabra prohibida: ");
    scanf("%49s",palabra);
    

    FILE *archivo = fopen("origen.txt","r");
    if(archivo == NULL){
        printf("Error al abrir el archivo\n");
        return 1;
    }

    FILE *copia = fopen("copia.txt","w");
    if(copia == NULL){
        printf("Error al abrir el archivo\n");
        fclose(archivo);
        return 1;
    }
    char linea[256];
    while(fgets(linea, sizeof(linea),archivo)!= NULL){
        if(strstr(linea, palabra)== NULL){
            fputs(linea, copia);
        }
    }
    fclose(archivo);
    fclose(copia);
    printf("Proceso terminado, revisa el archivo copia.txt\n");
    return 0;
}
