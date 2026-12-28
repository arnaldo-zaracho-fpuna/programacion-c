#include <stdio.h>
#include <string.h>
typedef struct{
    int legajo;
    char nombre[30];
    float nota;
}Alumno;
int main(){
    Alumno curso[3] = {
        {101, "Juan Perez", 7.5f},
        {102, "Diego Bobo", 5.7f},
        {103, "Hernan Arce", 8.9f}
    };
    FILE *archivo = fopen("alumnos.bin","wb");
    if(archivo == NULL){
        printf("Error al abrir el archivo\n");
        return 1;
    }
    fwrite(curso,sizeof(Alumno),3,archivo);
    fclose(archivo);

    archivo = fopen("alumnos.bin","ab");
    if(archivo == NULL){
        printf("Error al abrir el archivo\n");
        return 1;
    }
    Alumno aux;
    printf("Ingrese el legajo del nuevo alumno: ");
    while(scanf("%d",&aux.legajo)!= 1 || aux.legajo < 0){
        printf("Error,ingrese un legajo valido\n");
        while(getchar()!= '\n');
    }
    while(getchar()!= '\n');

    printf("Ingrese el nombre del nuevo alumno: ");
    fgets(aux.nombre, sizeof(aux.nombre),stdin);
    aux.nombre[strcspn(aux.nombre, "\n")] = '\0';

    printf("Ingrese la nota del nuevo alumno(0.0 - 10.0): ");
    while(scanf("%f",&aux.nota)!= 1 || aux.nota < 0.0f || aux.nota > 10.0f){
        printf("Error, ingrese una nota valida\n");
        while(getchar()!= '\n');
    }
    while(getchar()!= '\n');

    fwrite(&aux, sizeof(Alumno),1,archivo);
    fclose(archivo);

    archivo = fopen("alumnos.bin","rb");
    if(archivo == NULL){
        printf("Error al abrir el archivo\n");
        return 1;
    }

    fseek(archivo, 0 , SEEK_END);
    int cantidad = ftell(archivo) / sizeof(Alumno);
    printf("El total de alumnos que hay es de: %d\n",cantidad);
    
    rewind(archivo);
    while(fread(&aux,sizeof(Alumno), 1, archivo)== 1){
        printf("Legajo: %d | Nombre: %s | Nota: %.2f\n",aux.legajo, aux.nombre,aux.nota);
    }
    fclose(archivo);

    archivo = fopen("alumnos.bin","rb");
    if(archivo == NULL){
        printf("Error al abrir el archivo\n");
        return 1;
    }
    FILE *reporte = fopen("reporte_alumnos.csv","w");
    if(reporte == NULL){
        printf("Error al abrir el archivo\n");
        fclose(archivo);
        return 1;
    }
    int reprobados = 0;
    int aprobados = 0;
    fprintf(reporte, "Legajo, Nombre, Nota, Estado\n");
    while(fread(&aux,sizeof(Alumno),1,archivo)== 1){
        if(aux.nota >= 6.0f){
            fprintf(reporte, "%d,%s,%.2f,Aprobado\n",aux.legajo,aux.nombre,aux.nota);
            aprobados++;
        }else{
            fprintf(reporte, "%d,%s,%.2f,Reprobado\n",aux.legajo,aux.nombre,aux.nota);
            reprobados++;
        }
    }
    fclose(archivo);
    fclose(reporte);
    printf("La cantidad total de aprobados es de: %d\n",aprobados);
    printf("La cantidad total de reprobados es de: %d\n",reprobados);
    return 0;
}
