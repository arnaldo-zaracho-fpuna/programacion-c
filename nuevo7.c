#include <stdio.h>
#include <string.h>
typedef struct{
    int codigo;
    char nombre[25];
    char categoria[20];
    float precio;
}Producto;
int main(){
    Producto inventario[5] = {
        {101, "Fideo", "Pasta", 25.50f},
        {102, "Arroz", "Cereal", 17.20f},
        {103, "Pollo", "Carne", 40.30f},
        {104, "Ñoquis", "Pasta", 18.29f},
        {105, "Atun", "Pez", 21.50f}
    };
    FILE *archivo = fopen("inventario.bin","wb");
    if(archivo == NULL){
        printf("Error al abrir el archivo\n");
        return 1;
    }
    fwrite(inventario, sizeof(Producto),5,archivo);
    fclose (archivo);

    archivo = fopen("inventario.bin","r+b");
    if(archivo == NULL){
        printf("Error al abrir el archivo\n");
        return 1;
    }
    
    char categoria_buscada[25];
    printf("Ingrese una categoria a buscar: ");
    fgets(categoria_buscada, sizeof(categoria_buscada),stdin);
    categoria_buscada[strcspn(categoria_buscada, "\n")] = '\0';

    float porcentaje;
    printf("Ingrese un porcentaje de aumento: ");
    while(scanf("%f",&porcentaje)!= 1 || porcentaje < 0.0f || porcentaje > 100.0f){
        printf("Error, Ingrese un porcentaje valido del 1 al 100");
        while(getchar()!= '\n');
    }
    while(getchar()!= '\n');

    Producto p;
    int actualizados = 0;
    while(fread(&p, sizeof(Producto),1, archivo)== 1){
        if(strcmp(p.categoria, categoria_buscada)== 0){
            p.precio = p.precio +(p.precio * porcentaje / 100.0f);
            fseek(archivo, -(long)sizeof(Producto), SEEK_CUR);
            fwrite(&p, sizeof(Producto),1,archivo);
            actualizados++;
        }
    }
    if(actualizados == 0){
        printf("No se encontraron productos de esa categoria\n");
    }else{
        printf("\n=== INVENTARIO ACTUALIZADO (%d productos modificados) ===\n", actualizados);
        rewind(archivo);
        while (fread(&p, sizeof(Producto), 1, archivo) == 1) {
            printf("Codigo: %d | Nombre: %-10s | Categoria: %-10s | Precio: %.2f\n",
                p.codigo, p.nombre, p.categoria, p.precio);
        }

    }
    fclose(archivo);
    return 0;
}