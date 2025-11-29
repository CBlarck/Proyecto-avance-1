// Sistema de Reserva de Boletos de Avion.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//

#include <iostream>
#include <vector>
#include <Windows.h>
#include "Menu.h"
#include "Usuario.h"

using namespace std;

class SistemaPrincipal
{

public: 
    //atributos
    int op;
    Usuario usuario;
    string nombre, correo, password;

public: 
    //metodos
    SistemaPrincipal()
    {
        cout << "1 - Iniciar Sesion\n2 - Registrar Usuario (Solo Administradores)" << endl;
        cin >> op;
        system("cls");


        switch (op)
        {
        case 1:
            if (usuario.IniciarSesion())

            {
                Menu menu;
                menu.MostrarMenu();
            }
                else
               cout << "Error al iniciar sesion." << endl;
            break;

        case 2:
            if (usuario.IniciarSesion()){
            
            
                if (usuario.rol == "admin") {

                    cout << "Introduce el nombre, el correo y el password del usuario" << endl;
                    cin >> nombre;
                    cin >> correo;
                    cin >> password;
                }
               

                else {
                    Menu menu;
                }
                   

                if (usuario.RegistrarUsuario(nombre, correo, password))
                {
                    Menu menu;
                    menu.MostrarMenu();
                }
                else {
                    cout << "Acceso denegado. Solo administradores pueden registrar usuarios.\n";
                    return;
                }
                break;
            
            }
                
        default:
            break;


        }
    }
};

int main()
{
    SistemaPrincipal();
}