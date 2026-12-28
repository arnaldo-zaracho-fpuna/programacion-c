#include <stdio.h>
#include <string.h>
typedef struct{
    int codigo;
    char nombre[25];
    float precio;
}Producto;
void AgregarProducto(){
    Producto temp;
    int nuevo_codigo;
    printf("Ingrese el codigo del nuevo producto: ");
    while(scanf("%d",&nuevo_codigo)!= 1 || nuevo_codigo < 0){
        printf("Error,ingrese un codigo valido\n");
        while(getchar()!= '\n');
    }
    while(getchar()!= '\n');
    
    temp.codigo = nuevo_codigo;
    FILE *lectura = fopen("productos.bin", "rb");
    if(lectura != NULL){
        Producto aux;
        while(fread(&aux, sizeof(Producto),1, lectura) == 1){
            if(nuevo_codigo == aux.codigo){
                printf("Error,ya existe un producto con ese codigo\n");
                fclose(lectura);
                return;
            }
        }
        fclose(lectura);
    }

    printf("Ingrese el nombre del nuevo producto: ");
    fgets(temp.nombre, sizeof(temp.nombre),stdin);
    temp.nombre[strcspn(temp.nombre, "\n")] = '\0';

    printf("Ingrese el precio del nuevo producto: ");
    while(scanf("%f",&temp.precio)!= 1 || temp.precio <= 0.0f){
        printf("Error,ingrese un precio valido\n");
        while(getchar()!= '\n');
    }
    while(getchar()!= '\n');

    FILE *archivo = fopen("productos.bin", "ab");
    if(archivo == NULL){
        printf("Error al abrir el archivo\n");
        return;
    }
    fwrite(&temp, sizeof(Producto),1,archivo);
    fclose(archivo);
    printf("Producto agregado correctamente\n");
}
void ListarProductos(){
    FILE *archivo = fopen("productos.bin", "rb");
    if(archivo == NULL){
        printf("Error al abrir el archivo\n");
        return;
    }
    fseek(archivo, 0, SEEK_END);
    int cantidad = ftell(archivo)/ sizeof(Producto);
    printf("La cantidad de productos que hay es de: %d\n",cantidad);
    Producto temp;
    printf("Listado de productos:\n");
    rewind(archivo);
    while(fread(&temp,sizeof(Producto),1, archivo)== 1){
        printf("Codigo: %d | Nombre: %s | Precio: %.2f\n",temp.codigo,temp.nombre,temp.precio);
    }
    fclose(archivo);
}
void ModificarPrecio(){
    int codigo_buscar;
    FILE *archivo = fopen("productos.bin","r+b");
    if(archivo == NULL){
        printf("Error al abrir el archivo\n");
        return;
    }
    printf("Ingrese el codigo del producto a modificar: ");
    while(scanf("%d",&codigo_buscar)!= 1 || codigo_buscar < 0){
        printf("Error, ingrese un codigo valido\n");
        while(getchar()!= '\n');
    }
    while(getchar()!= '\n');

    Producto temp;
    int encontrado = 0;
    while(fread(&temp, sizeof(Producto),1,archivo)== 1){
        if(temp.codigo == codigo_buscar){
            encontrado = 1;
            printf("Ingrese el nuevo precio del producto: ");
            while(scanf("%f",&temp.precio)!= 1 || temp.precio <= 0.0f){
                printf("Error,ingrese un precio valido\n");
                while(getchar()!= '\n');
            }
            while(getchar()!= '\n');

            fseek(archivo, -(long)sizeof(Producto), SEEK_CUR);
            fwrite(&temp,sizeof(Producto),1,archivo);
            break;
        }
    }
    if(encontrado == 0){
        printf("No se encontró ningun producto con el codigo: %d\n",codigo_buscar);
    }
    fclose(archivo);
}
void ExportarProducto(){
    FILE *archivo = fopen("productos.bin","rb");
    if(archivo == NULL){
        printf("Error al abrir el archivo\n");
        return;
    }
    FILE *csv = fopen("catalogo.csv","w");
    if(csv == NULL){
        printf("Error al abrir el archivo\n");
        fclose(archivo);
        return;
    }
    Producto p;
    fprintf(csv, "Codigo,Nombre,Precio\n");
    int exportados = 0;
    while(fread(&p, sizeof(Producto),1,archivo)== 1){
        fprintf(csv, "%d,%s,%.2f\n",p.codigo,p.nombre,p.precio);
        exportados++;
    }
    fclose(archivo);
    fclose(csv);
    printf("La cantidad de productos exportados es de: %d\n",exportados);
}
int main(){
    int opcion;
    
    do{
        printf("Estas son las opciones que tenemos disponibles\n");
        printf("1- Agregar producto\n");
        printf("2- Listar productos\n");
        printf("3- Modificar precio\n");
        printf("4- Exportar producto\n");
        printf("5- Salir\n");
        printf("Ingrese tu opcion(1- 5): ");
        while(scanf("%d",&opcion)!= 1 || opcion < 1 || opcion > 5){
            printf("Opcion invalida,ingrese un numero entre 1 y 5\n");
            while(getchar()!='\n');
        }
        while(getchar()!='\n');

        if(opcion == 1)AgregarProducto();
        if(opcion == 2)ListarProductos();
        if(opcion == 3)ModificarPrecio();
        if(opcion == 4)ExportarProducto();
        if(opcion == 5)printf("Saliendo del programa...\n");
    }while(opcion!= 5);
    return 0;
}