#include "Usuario.h"
#include <iostream>
#include <vector>
#include <fstream>
#include<sstream>
#include "AdministradorDeSesion.h"

bool Usuario::IniciarSesion()
{
    //Para uso del Admin de sesion
    AdministradorDeSesion adminSesion;
    int idUsuario = 0;

    cout << "Usuario (correo): ";
	cin >> correo;

	cout << "Password: ";
	cin >> password;

	//crear un vector de ususarios en memoria
	vector<shared_ptr<Usuario>> usuarios = ObtenerUsuarios();

	//recorrer el vector de usuarios y checar al usuario que está iniciando sesión 
	for (const shared_ptr<Usuario>& usuario : usuarios)
	{

		if (usuario->ValidarInicioSesion(correo, password))
		{
            idUsuario = usuario->getId();
            rol = usuario->rol;
            break;
		/*	cout << "Inicio de sesión exitoso!" << endl;
            getchar();
			return true;*/
		}
	}

    if (adminSesion.login(correo, password, usuarios)) {
        std::cout << "\nSesión iniciada correctamente para: " << correo << endl;
        return true;
        
     /*   if (adminSesion.isLoggedIn(idUsuario)) {
            auto usuario = adminSesion.getSesionUsuario(idUsuario);
            std::cout << "Usuario activo: " << usuario->getCorreo() << endl;
        }
        getchar();
        return true;*/
    }
    else {
        std::cout << "\nCredenciales inválidas.\n";
    }

	return false; 
}

int Usuario::getId() const

{
    return id;
}

string Usuario::getCorreo() const
{
    return correo;
}

bool Usuario::RegistrarUsuario(string nombre, string correo, string password)
{
    
    //Solo admin registra usuarios 

    if (rol != "admin") {
        cout << "Solo el administrador puede registrar usuarios.\n";
        return false; 
    }
    
    vector<shared_ptr<Usuario>> usuarios = ObtenerUsuarios();

    for (const shared_ptr<Usuario>& usuario : usuarios)
    {
        id = usuario->getId();
    }
    id++;   //incrementar en 1 el id para guardar el siguiente

    //Guardar usuario en archivo de texto

    ofstream outputFile("usuarios.txt", ios::app);

    if (outputFile.is_open())
    {
        outputFile << id << " " << nombre << " " << correo << " " << password << " cliente"<<endl;
        outputFile.close();
        cout << "Usuario registrado exitosamente.\n";
        getchar();
        return true;
    }
    else
        return false;
}

vector<shared_ptr<Usuario>> Usuario::ObtenerUsuarios()
{
    vector<shared_ptr<Usuario>> usuariosReg;
    //leer el archivo usuarios.txt y sacar los datos linea por linea
    
    ifstream inputFile("usuarios.txt");

    if (!inputFile.is_open()) {
        cout << "No se pudo abrir usuarios.txt\n";
        return usuariosReg;
    }

    string line, word;

    while (getline(inputFile, line)) {
        stringstream ss(line);
        vector<string> data;

        while (ss >> word)
            data.push_back(word);

        if (data.size() == 5) {
            usuariosReg.push_back(make_shared<Usuario>(
                stoi(data[0]), data[1], data[2], data[3], data[4]
            ));
        }
    }

    inputFile.close();
    return usuariosReg;
}