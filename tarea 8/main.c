#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "json.h"

#define DATA_FILE "data/biblioteca.json"
#define TITLE_LEN 100
#define NAME_LEN 80
#define DATE_LEN 11

typedef struct { int id; char title[TITLE_LEN], author[NAME_LEN], publisher[NAME_LEN]; int year, total, available; } Book;
typedef struct { int id; char name[NAME_LEN], email[NAME_LEN], phone[24]; } Student;
typedef struct { int id; char name[NAME_LEN], role[NAME_LEN], email[NAME_LEN]; } Employee;
typedef struct { int id, bookId, studentId, employeeId; char loanDate[DATE_LEN], dueDate[DATE_LEN], returnDate[DATE_LEN]; int returned; } Loan;

static Book *books = NULL; static size_t bookCount = 0;
static Student *students = NULL; static size_t studentCount = 0;
static Employee *employees = NULL; static size_t employeeCount = 0;
static Loan *loans = NULL; static size_t loanCount = 0;

static void pause_screen(void) { printf("\nPresione ENTER para continuar..."); getchar(); }
static void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[H");
#endif
}
static void colors(void) {
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE); DWORD mode = 0;
    if (GetConsoleMode(h, &mode)) SetConsoleMode(h, mode | 0x0004);
#endif
}
static void header(const char *title) {
    clear_screen();
    printf("\033[1;36m+------------------------------------------------------------+\033[0m\n");
    printf("\033[1;36m|                 LIBRARY SYSTEM - BIBLIOTECA                |\033[0m\n");
    printf("\033[1;36m+------------------------------------------------------------+\033[0m\n");
    printf("\033[1;33m  %s\033[0m\n\n", title);
}
static void read_line(const char *prompt, char *out, size_t size) {
    size_t n;
    printf("%s", prompt);
    if (!fgets(out, (int)size, stdin)) { out[0] = '\0'; return; }
    n = strlen(out);
    if (n && out[n-1] == '\n') out[n-1] = '\0';
    else { int ch; while ((ch=getchar())!='\n' && ch!=EOF) {} }
}
static int read_int(const char *prompt, int min, int max) {
    char buf[64], *end; long v;
    for (;;) {
        read_line(prompt, buf, sizeof(buf));
        if (!buf[0]) { puts("Entrada obligatoria."); continue; }
        v = strtol(buf, &end, 10);
        while (*end && isspace((unsigned char)*end)) end++;
        if (*end == '\0' && end != buf && v >= min && v <= max) return (int)v;
        printf("Ingrese un numero entre %d y %d.\n", min, max);
    }
}
static int valid_email(const char *s) { return strchr(s,'@') != NULL && strchr(s,'.') != NULL; }
static int leap(int y) { return (y%4==0 && y%100!=0) || y%400==0; }
static int valid_date(const char *s) {
    int y,m,d,days;
    if (strlen(s)!=10 || s[4]!='-' || s[7]!='-') return 0;
    if (sscanf(s,"%4d-%2d-%2d",&y,&m,&d)!=3) return 0;
    if (y<2000 || y>2100 || m<1 || m>12) return 0;
    days = (m==4||m==6||m==9||m==11)?30:(m==2?(leap(y)?29:28):31);
    return d>=1 && d<=days;
}
static void read_date(const char *prompt, char out[DATE_LEN]) {
    for (;;) { read_line(prompt,out,DATE_LEN); if(valid_date(out)) return; puts("Fecha invalida. Use AAAA-MM-DD (ej. 2026-12-10)."); }
}
static int next_id_book(void) { int m=0; size_t i; for(i=0;i<bookCount;i++)if(books[i].id>m)m=books[i].id; return m+1; }
static int next_id_student(void) { int m=0; size_t i; for(i=0;i<studentCount;i++)if(students[i].id>m)m=students[i].id; return m+1; }
static int next_id_employee(void) { int m=0; size_t i; for(i=0;i<employeeCount;i++)if(employees[i].id>m)m=employees[i].id; return m+1; }
static int next_id_loan(void) { int m=0; size_t i; for(i=0;i<loanCount;i++)if(loans[i].id>m)m=loans[i].id; return m+1; }

static int add_book_mem(Book x) { Book *p=(Book*)realloc(books,(bookCount+1)*sizeof(Book)); if(!p)return 0; books=p; books[bookCount++]=x; return 1; }
static int add_student_mem(Student x) { Student *p=(Student*)realloc(students,(studentCount+1)*sizeof(Student)); if(!p)return 0; students=p; students[studentCount++]=x; return 1; }
static int add_employee_mem(Employee x) { Employee *p=(Employee*)realloc(employees,(employeeCount+1)*sizeof(Employee)); if(!p)return 0; employees=p; employees[employeeCount++]=x; return 1; }
static int add_loan_mem(Loan x) { Loan *p=(Loan*)realloc(loans,(loanCount+1)*sizeof(Loan)); if(!p)return 0; loans=p; loans[loanCount++]=x; return 1; }

static JValue *obj_num(int n) { return json_number(n); }
static void set_s(JValue *o,const char*k,const char*v){json_object_set(o,k,json_string(v));}
static void set_n(JValue *o,const char*k,int v){json_object_set(o,k,obj_num(v));}
static const char *get_s(JValue *o,const char*k){return json_as_string(json_object_get(o,k));}
static int get_n(JValue *o,const char*k){return (int)json_as_number(json_object_get(o,k),0);}

static int save_data(void) {
    JValue *root=json_object(), *a; char *text; FILE *f; size_t i;
    if(!root)return 0;
    a=json_array();
    for(i=0;i<bookCount;i++){JValue *o=json_object();set_n(o,"id",books[i].id);set_s(o,"title",books[i].title);set_s(o,"author",books[i].author);set_s(o,"publisher",books[i].publisher);set_n(o,"year",books[i].year);set_n(o,"total",books[i].total);set_n(o,"available",books[i].available);json_array_add(a,o);}
    json_object_set(root,"books",a);
    a=json_array();
    for(i=0;i<studentCount;i++){JValue *o=json_object();set_n(o,"id",students[i].id);set_s(o,"name",students[i].name);set_s(o,"email",students[i].email);set_s(o,"phone",students[i].phone);json_array_add(a,o);}
    json_object_set(root,"students",a);
    a=json_array();
    for(i=0;i<employeeCount;i++){JValue *o=json_object();set_n(o,"id",employees[i].id);set_s(o,"name",employees[i].name);set_s(o,"role",employees[i].role);set_s(o,"email",employees[i].email);json_array_add(a,o);}
    json_object_set(root,"employees",a);
    a=json_array();
    for(i=0;i<loanCount;i++){JValue *o=json_object();set_n(o,"id",loans[i].id);set_n(o,"bookId",loans[i].bookId);set_n(o,"studentId",loans[i].studentId);set_n(o,"employeeId",loans[i].employeeId);set_s(o,"loanDate",loans[i].loanDate);set_s(o,"dueDate",loans[i].dueDate);set_s(o,"returnDate",loans[i].returnDate);set_n(o,"returned",loans[i].returned);json_array_add(a,o);}
    json_object_set(root,"loans",a);
    text=json_stringify(root); json_free(root);
    if(!text)return 0;
    f=fopen(DATA_FILE,"w");
    if(!f){free(text);return 0;}
    fprintf(f,"%s\n",text); fclose(f); free(text); return 1;
}
static void load_data(void) {
    FILE *f=fopen(DATA_FILE,"r"); long n; char *buf; JValue *root,*a,*o; size_t i;
    if(!f)return;
    fseek(f,0,SEEK_END); n=ftell(f); rewind(f);
    if(n<0){fclose(f);return;}
    buf=(char*)malloc((size_t)n+1); if(!buf){fclose(f);return;}
    if(fread(buf,1,(size_t)n,f)!=(size_t)n){free(buf);fclose(f);return;}
    buf[n]='\0'; fclose(f); root=json_parse(buf); free(buf);
    if(!root){puts("Advertencia: JSON invalido. Se inicia con datos vacios.");return;}
    a=json_object_get(root,"books");
    for(i=0;a&&i<a->count;i++){Book x; o=json_array_get(a,i); memset(&x,0,sizeof(x));x.id=get_n(o,"id");snprintf(x.title,sizeof(x.title),"%s",get_s(o,"title"));snprintf(x.author,sizeof(x.author),"%s",get_s(o,"author"));snprintf(x.publisher,sizeof(x.publisher),"%s",get_s(o,"publisher"));x.year=get_n(o,"year");x.total=get_n(o,"total");x.available=get_n(o,"available");add_book_mem(x);}
    a=json_object_get(root,"students");
    for(i=0;a&&i<a->count;i++){Student x;o=json_array_get(a,i);memset(&x,0,sizeof(x));x.id=get_n(o,"id");snprintf(x.name,sizeof(x.name),"%s",get_s(o,"name"));snprintf(x.email,sizeof(x.email),"%s",get_s(o,"email"));snprintf(x.phone,sizeof(x.phone),"%s",get_s(o,"phone"));add_student_mem(x);}
    a=json_object_get(root,"employees");
    for(i=0;a&&i<a->count;i++){Employee x;o=json_array_get(a,i);memset(&x,0,sizeof(x));x.id=get_n(o,"id");snprintf(x.name,sizeof(x.name),"%s",get_s(o,"name"));snprintf(x.role,sizeof(x.role),"%s",get_s(o,"role"));snprintf(x.email,sizeof(x.email),"%s",get_s(o,"email"));add_employee_mem(x);}
    a=json_object_get(root,"loans");
    for(i=0;a&&i<a->count;i++){Loan x;o=json_array_get(a,i);memset(&x,0,sizeof(x));x.id=get_n(o,"id");x.bookId=get_n(o,"bookId");x.studentId=get_n(o,"studentId");x.employeeId=get_n(o,"employeeId");snprintf(x.loanDate,sizeof(x.loanDate),"%s",get_s(o,"loanDate"));snprintf(x.dueDate,sizeof(x.dueDate),"%s",get_s(o,"dueDate"));snprintf(x.returnDate,sizeof(x.returnDate),"%s",get_s(o,"returnDate"));x.returned=get_n(o,"returned");add_loan_mem(x);}
    json_free(root);
}
static int find_book(int id){size_t i;for(i=0;i<bookCount;i++)if(books[i].id==id)return (int)i;return -1;}
static int find_student(int id){size_t i;for(i=0;i<studentCount;i++)if(students[i].id==id)return (int)i;return -1;}
static int find_employee(int id){size_t i;for(i=0;i<employeeCount;i++)if(employees[i].id==id)return (int)i;return -1;}

static void list_books(void) {
    size_t i; puts("+------+------------------------------+----------------------+----------+");
    puts("| ID   | TITULO                       | AUTOR                | DISP.    |");
    puts("+------+------------------------------+----------------------+----------+");
    for(i=0;i<bookCount;i++)printf("| %-4d | %-28.28s | %-20.20s | %2d/%-5d |\n",books[i].id,books[i].title,books[i].author,books[i].available,books[i].total);
    if(!bookCount)puts("| No hay libros registrados.                                      |");
    puts("+------+------------------------------+----------------------+----------+");
}
static void list_students(void){size_t i;puts("\n--- ESTUDIANTES ---");for(i=0;i<studentCount;i++)printf("ID:%d | %s | %s | %s\n",students[i].id,students[i].name,students[i].email,students[i].phone);if(!studentCount)puts("Sin estudiantes.");}
static void list_employees(void){size_t i;puts("\n--- EMPLEADOS ---");for(i=0;i<employeeCount;i++)printf("ID:%d | %s | %s | %s\n",employees[i].id,employees[i].name,employees[i].role,employees[i].email);if(!employeeCount)puts("Sin empleados.");}
static void list_loans(void){size_t i;puts("\n--- PRESTAMOS ---");for(i=0;i<loanCount;i++)printf("ID:%d | Libro:%d | Estudiante:%d | Empleado:%d | %s a %s | %s\n",loans[i].id,loans[i].bookId,loans[i].studentId,loans[i].employeeId,loans[i].loanDate,loans[i].dueDate,loans[i].returned?"DEVUELTO":"ACTIVO");if(!loanCount)puts("Sin prestamos.");}

static void add_book(void) {
    Book x; memset(&x,0,sizeof(x)); x.id=next_id_book();
    read_line("Titulo: ",x.title,sizeof(x.title)); read_line("Autor: ",x.author,sizeof(x.author)); read_line("Editorial: ",x.publisher,sizeof(x.publisher));
    if(!x.title[0]||!x.author[0]){puts("Titulo y autor son obligatorios.");return;}
    x.year=read_int("Anio de publicacion (1450-2100): ",1450,2100); x.total=read_int("Cantidad de ejemplares (1-9999): ",1,9999); x.available=x.total;
    if(!add_book_mem(x))puts("Error: memoria insuficiente.");else if(save_data())printf("Libro registrado con ID %d.\n",x.id);else puts("No se pudo guardar el JSON.");
}
static void add_student(void) {
    Student x; memset(&x,0,sizeof(x));x.id=next_id_student();read_line("Nombre completo: ",x.name,sizeof(x.name));read_line("Correo: ",x.email,sizeof(x.email));read_line("Telefono: ",x.phone,sizeof(x.phone));
    if(!x.name[0]||!valid_email(x.email)){puts("Nombre obligatorio y correo con formato valido.");return;}
    if(!add_student_mem(x))puts("Error de memoria.");else if(save_data())printf("Estudiante registrado. ID %d.\n",x.id);else puts("Error guardando JSON.");
}
static void add_employee(void) {
    Employee x;memset(&x,0,sizeof(x));x.id=next_id_employee();read_line("Nombre completo: ",x.name,sizeof(x.name));read_line("Cargo: ",x.role,sizeof(x.role));read_line("Correo: ",x.email,sizeof(x.email));
    if(!x.name[0]||!x.role[0]||!valid_email(x.email)){puts("Nombre, cargo y correo valido son obligatorios.");return;}
    if(!add_employee_mem(x))puts("Error de memoria.");else if(save_data())printf("Empleado registrado. ID %d.\n",x.id);else puts("Error guardando JSON.");
}
static void remove_book(void) {
    int id,idx;size_t i;id=read_int("ID del libro a eliminar: ",1,1000000);idx=find_book(id);
    if(idx<0){puts("Libro no encontrado.");return;}
    for(i=0;i<loanCount;i++)if(loans[i].bookId==id&&!loans[i].returned){puts("No se puede eliminar: tiene un prestamo activo.");return;}
    for(i=(size_t)idx;i+1<bookCount;i++) books[i]=books[i+1];
    bookCount--;
    if(!bookCount){free(books);books=NULL;}
    else { Book *tmp=(Book*)realloc(books,bookCount*sizeof(Book)); if(tmp) books=tmp; }
    puts(save_data()?"Libro eliminado.":"Error guardando cambios.");
}
static void remove_student(void) {
    int id,idx;size_t i;id=read_int("ID del estudiante: ",1,1000000);idx=find_student(id);if(idx<0){puts("No encontrado.");return;}
    for(i=0;i<loanCount;i++)if(loans[i].studentId==id&&!loans[i].returned){puts("No se puede eliminar: tiene prestamos activos.");return;}
    for(i=(size_t)idx;i+1<studentCount;i++) students[i]=students[i+1];
    studentCount--;
    if(!studentCount){free(students);students=NULL;}
    else { Student *tmp=(Student*)realloc(students,studentCount*sizeof(Student)); if(tmp) students=tmp; }
    puts(save_data()?"Estudiante eliminado.":"Error guardando.");
}
static void remove_employee(void) {
    int id,idx;size_t i;id=read_int("ID del empleado: ",1,1000000);idx=find_employee(id);if(idx<0){puts("No encontrado.");return;}
    for(i=0;i<loanCount;i++)if(loans[i].employeeId==id){puts("No se puede eliminar: el empleado aparece en el historial de prestamos.");return;}
    for(i=(size_t)idx;i+1<employeeCount;i++) employees[i]=employees[i+1];
    employeeCount--;
    if(!employeeCount){free(employees);employees=NULL;}
    else { Employee *tmp=(Employee*)realloc(employees,employeeCount*sizeof(Employee)); if(tmp) employees=tmp; }
    puts(save_data()?"Empleado eliminado.":"Error guardando.");
}
static void create_loan(void) {
    Loan x;int bi,si,ei;memset(&x,0,sizeof(x));
    if(!bookCount||!studentCount||!employeeCount){puts("Debe registrar al menos un libro, estudiante y empleado.");return;}
    list_books();bi=read_int("ID del libro: ",1,1000000);bi=find_book(bi);if(bi<0){puts("Libro inexistente.");return;}if(books[bi].available<=0){puts("No hay ejemplares disponibles.");return;}
    list_students();si=read_int("ID del estudiante: ",1,1000000);si=find_student(si);if(si<0){puts("Estudiante inexistente.");return;}
    list_employees();ei=read_int("ID del empleado: ",1,1000000);ei=find_employee(ei);if(ei<0){puts("Empleado inexistente.");return;}
    x.id=next_id_loan();x.bookId=books[bi].id;x.studentId=students[si].id;x.employeeId=employees[ei].id;
    read_date("Fecha de prestamo (AAAA-MM-DD): ",x.loanDate);read_date("Fecha limite de devolucion (AAAA-MM-DD): ",x.dueDate);
    if(strcmp(x.dueDate,x.loanDate)<=0){puts("La fecha limite debe ser posterior a la fecha del prestamo.");return;}
    x.returnDate[0]='\0';x.returned=0;
    if(!add_loan_mem(x)){puts("Memoria insuficiente.");return;}books[bi].available--;
    if(save_data())printf("Prestamo #%d registrado correctamente.\n",x.id);else puts("Error al guardar. Revise el archivo JSON.");
}
static void return_loan(void) {
    int id;size_t i;int bi=-1;id=read_int("ID del prestamo a devolver: ",1,1000000);
    for(i=0;i<loanCount;i++)if(loans[i].id==id)break;
    if(i==loanCount){puts("Prestamo no encontrado.");return;}if(loans[i].returned){puts("Este prestamo ya fue devuelto.");return;}
    read_date("Fecha efectiva de devolucion (AAAA-MM-DD): ",loans[i].returnDate);
    if(strcmp(loans[i].returnDate,loans[i].loanDate)<0){loans[i].returnDate[0]='\0';puts("La devolucion no puede ser anterior al prestamo.");return;}
    loans[i].returned=1;bi=find_book(loans[i].bookId);if(bi>=0&&books[bi].available<books[bi].total)books[bi].available++;
    puts(save_data()?"Devolucion registrada.":"Error guardando la devolucion.");
}
static void search_book(void) {
    char q[100];size_t i;int found=0;read_line("Titulo o autor a buscar: ",q,sizeof(q));
    for(i=0;i<bookCount;i++)if(strstr(books[i].title,q)||strstr(books[i].author,q)){printf("ID:%d | %s | %s | disponibles %d\n",books[i].id,books[i].title,books[i].author,books[i].available);found=1;}
    if(!found)puts("No se encontraron coincidencias.");
}
static void books_menu(void){int op;do{header("GESTION DE LIBROS");puts("1. Registrar libro\n2. Listar libros\n3. Buscar libro\n4. Eliminar libro\n0. Volver");op=read_int("\nOpcion: ",0,4);switch(op){case 1:add_book();pause_screen();break;case 2:list_books();pause_screen();break;case 3:search_book();pause_screen();break;case 4:remove_book();pause_screen();break;}}while(op);}
static void students_menu(void){int op;do{header("GESTION DE ESTUDIANTES");puts("1. Registrar estudiante\n2. Listar estudiantes\n3. Eliminar estudiante\n0. Volver");op=read_int("\nOpcion: ",0,3);switch(op){case 1:add_student();pause_screen();break;case 2:list_students();pause_screen();break;case 3:remove_student();pause_screen();break;}}while(op);}
static void employees_menu(void){int op;do{header("GESTION DE EMPLEADOS");puts("1. Registrar empleado\n2. Listar empleados\n3. Eliminar empleado\n0. Volver");op=read_int("\nOpcion: ",0,3);switch(op){case 1:add_employee();pause_screen();break;case 2:list_employees();pause_screen();break;case 3:remove_employee();pause_screen();break;}}while(op);}
static void loans_menu(void){int op;do{header("PRESTAMOS Y DEVOLUCIONES");puts("1. Registrar prestamo\n2. Registrar devolucion\n3. Historial de prestamos\n0. Volver");op=read_int("\nOpcion: ",0,3);switch(op){case 1:create_loan();pause_screen();break;case 2:return_loan();pause_screen();break;case 3:list_loans();pause_screen();break;}}while(op);}
static void reports(void){header("CONSULTAS Y REPORTES");printf("Libros registrados: %lu\nEstudiantes: %lu\nEmpleados: %lu\nPrestamos historicos: %lu\n", (unsigned long)bookCount,(unsigned long)studentCount,(unsigned long)employeeCount,(unsigned long)loanCount);list_books();list_loans();pause_screen();}
static void free_all(void){free(books);free(students);free(employees);free(loans);books=NULL;students=NULL;employees=NULL;loans=NULL;}
static void run_tests(void) {
    printf("TEST 1 - Validacion de fecha correcta: %s\n",valid_date("2026-12-10")?"PASS":"FAIL");
    printf("TEST 2 - Rechazo de fecha imposible: %s\n",!valid_date("2026-02-30")?"PASS":"FAIL");
    printf("TEST 3 - Validacion de correo: %s\n",valid_email("alumno@itla.edu.do")?"PASS":"FAIL");
    printf("TEST 4 - Rechazo de correo incorrecto: %s\n",!valid_email("correo-invalido")?"PASS":"FAIL");
    printf("TEST 5 - Orden de fechas ISO: %s\n",strcmp("2026-12-11","2026-12-10")>0?"PASS":"FAIL");
}
int main(int argc,char **argv) {
    int op;
    colors();
    if(argc>1&&strcmp(argv[1],"--test")==0){run_tests();return 0;}
    load_data();
    do {
        header("MENU PRINCIPAL");
        printf("  Libros disponibles en catalogo: %lu\n", (unsigned long)bookCount);
        printf("  Estudiantes registrados:        %lu\n", (unsigned long)studentCount);
        printf("  Empleados registrados:          %lu\n\n", (unsigned long)employeeCount);
        puts("  1. Gestion de libros");
        puts("  2. Gestion de estudiantes");
        puts("  3. Gestion de empleados");
        puts("  4. Prestamos y devoluciones");
        puts("  5. Consultas y reportes");
        puts("  6. Guardar datos");
        puts("  0. Salir");
        op=read_int("\n  Seleccione una opcion: ",0,6);
        switch(op){
            case 1:books_menu();break;case 2:students_menu();break;case 3:employees_menu();break;
            case 4:loans_menu();break;case 5:reports();break;
            case 6:header("GUARDAR DATOS");puts(save_data()?"Datos guardados correctamente.":"No se pudieron guardar los datos.");pause_screen();break;
            case 0:save_data();break;
        }
    } while(op!=0);
    free_all();
    header("SESION FINALIZADA");puts("Gracias por utilizar Library System.");return 0;
}
