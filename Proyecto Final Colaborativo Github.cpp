#include <iostream>
#include <string>
#include <iomanip>
 #include <fstream>

using namespace std;
const int MAX_PRODUCTOS_CATALOGO = 50;
const int MAX_ITEMS_CARRITO      = 20;
const int MAX_CARRITOS_USUARIO   = 2;
const int MAX_USUARIOS           = 20;

struct Producto {
    int    id;
    string nombre;
    double precio;
    int    stock;
};
 
struct ItemCarrito {
    int    idProducto;
    string nombreProducto;
    double precioUnitario;
    int    cantidad;
};
 
struct Carrito {
    int         id;
    ItemCarrito items[MAX_ITEMS_CARRITO];
    int         numItems;
    bool        pagado;
};
 
struct Usuario {
    int     id;
    string  nombre;
    string  email;
    Carrito carritos[MAX_CARRITOS_USUARIO];
    int     numCarritos;
};
 
struct Plataforma {
    Producto productos[MAX_PRODUCTOS_CATALOGO];
    int      numProductos;
    Usuario  usuarios[MAX_USUARIOS];
    int      numUsuarios;
};
 
 struct OrdenDeCompra {
    int         idOrden;
    Usuario     usuario;
    ItemCarrito productos[MAX_ITEMS_CARRITO];
    int         numProductos;
    double      subtotal;
    double      impuestos;
    double      envio;
    double      total;
};

void mostrarProducto(const Producto& p) {
    cout << "  [ID:" << setw(3) << p.id << "] "
         << left << setw(28) << p.nombre
         << " $" << fixed << setprecision(2) << right << setw(8) << p.precio
         << "  (stock: " << p.stock << ")\n";
}


double subtotalItem(const ItemCarrito& item) {
    return item.precioUnitario * item.cantidad;
}
 
void mostrarItem(const ItemCarrito& item) {
    cout << "    " << left  << setw(30) << item.nombreProducto
         << " x"  << setw(3) << item.cantidad
         << "  $" << fixed << setprecision(2) << setw(8) << item.precioUnitario
         << "  => Subtotal: $" << subtotalItem(item) << "\n";
}
 

double calcularTotalCarrito(const Carrito& c) {
    double total = 0.0;
    for (int i = 0; i < c.numItems; i++)
        total += subtotalItem(c.items[i]);
    return total;
}
 
void agregarProductoCarrito(Carrito& c, const Producto& p, int cantidad) {
    if (c.pagado) {
        cout << "  [!] El carrito #" << c.id << " ya fue pagado.\n";
        return;
    }
   
    for (int i = 0; i < c.numItems; i++) {
        if (c.items[i].idProducto == p.id) {
            c.items[i].cantidad += cantidad;
            cout << "  [+] Cantidad actualizada para \"" << p.nombre
                 << "\" (ahora: " << c.items[i].cantidad << ")\n";
            return;
        }
    }

    if (c.numItems >= MAX_ITEMS_CARRITO) {
        cout << "  [!] El carrito #" << c.id << " esta lleno.\n";
        return;
    }
    c.items[c.numItems].idProducto     = p.id;
    c.items[c.numItems].nombreProducto = p.nombre;
    c.items[c.numItems].precioUnitario = p.precio;
    c.items[c.numItems].cantidad       = cantidad;
    c.numItems++;
    cout << "  [+] \"" << p.nombre << "\" -> carrito #" << c.id << "\n";
}
 
void eliminarProductoCarrito(Carrito& c, int idProducto) {
    for (int i = 0; i < c.numItems; i++) {
        if (c.items[i].idProducto == idProducto) {
            cout << "  [-] \"" << c.items[i].nombreProducto
                 << "\" eliminado del carrito #" << c.id << ".\n";
            for (int j = i; j < c.numItems - 1; j++)
                c.items[j] = c.items[j + 1];
            c.numItems--;
            return;
        }
    }
    cout << "  [!] Producto ID " << idProducto << " no encontrado en carrito #" << c.id << ".\n";
}
 
void listarProductosCarrito(const Carrito& c) {
    cout << "\n  +-----------------------------------------------------+\n";
    cout << "  |  Carrito #" << c.id;
    if (c.pagado) cout << "  [PAGADO]";
    cout << "\n";
    cout << "  +-----------------------------------------------------+\n";
 
    if (c.numItems == 0) {
        cout << "  |  (carrito vacio)\n";
    } else {
        for (int i = 0; i < c.numItems; i++)
            mostrarItem(c.items[i]);
        cout << "  +-----------------------------------------------------+\n";
        cout << "  |  TOTAL: $" << fixed << setprecision(2) << calcularTotalCarrito(c) << "\n";
    }
    cout << "  +-----------------------------------------------------+\n";
}
 
int crearCarritoUsuario(Usuario& u, int& siguienteIdCarrito) {
    if (u.numCarritos >= MAX_CARRITOS_USUARIO) {
        cout << "\n  [!] \"" << u.nombre << "\" ya tiene el maximo de "
             << MAX_CARRITOS_USUARIO << " carritos permitidos.\n";
        return -1;
    }
    int nuevoId = siguienteIdCarrito++;
    u.carritos[u.numCarritos].id       = nuevoId;
    u.carritos[u.numCarritos].numItems = 0;
    u.carritos[u.numCarritos].pagado   = false;
    u.numCarritos++;
    cout << "\n  [OK] Carrito #" << nuevoId << " creado para \"" << u.nombre << "\".\n";
    return nuevoId;
}
 

int buscarCarritoEnUsuario(Usuario& u, int idCarrito) {
    for (int i = 0; i < u.numCarritos; i++)
        if (u.carritos[i].id == idCarrito) return i;
    return -1;
}
 

void listarCarritosUsuario(const Usuario& u) {
    cout << "\n+------------------------------------------------------+\n";
    cout << "|  Usuario #" << u.id << ": " << u.nombre << "\n";
    cout << "|  Email   : " << u.email << "\n";
    cout << "|  Carritos: " << u.numCarritos << " / " << MAX_CARRITOS_USUARIO << "\n";
    cout << "+------------------------------------------------------+\n";
 
    if (u.numCarritos == 0) {
        cout << "  (No tiene carritos)\n";
        return;
    }
    for (int i = 0; i < u.numCarritos; i++)
        listarProductosCarrito(u.carritos[i]);
}
 

void agregarProductoCatalogo(Plataforma& plat,
                              int id, const string& nombre,
                              double precio, int stock) {
    if (plat.numProductos >= MAX_PRODUCTOS_CATALOGO) return;
    plat.productos[plat.numProductos].id     = id;
    plat.productos[plat.numProductos].nombre = nombre;
    plat.productos[plat.numProductos].precio = precio;
    plat.productos[plat.numProductos].stock  = stock;
    plat.numProductos++;
}
 

int buscarIndiceProducto(const Plataforma& plat, int id) {
    for (int i = 0; i < plat.numProductos; i++)
        if (plat.productos[i].id == id) return i;
    return -1;
}
 
void listarCatalogo(const Plataforma& plat) {
    cout << "\n=== Catalogo de productos ===\n";
    for (int i = 0; i < plat.numProductos; i++)
        mostrarProducto(plat.productos[i]);
    cout << "\n";
}
 
void registrarUsuario(Plataforma& plat,
                       int id, const string& nombre, const string& email) {
    if (plat.numUsuarios >= MAX_USUARIOS) return;
    plat.usuarios[plat.numUsuarios].id          = id;
    plat.usuarios[plat.numUsuarios].nombre      = nombre;
    plat.usuarios[plat.numUsuarios].email       = email;
    plat.usuarios[plat.numUsuarios].numCarritos = 0;
    plat.numUsuarios++;
}
 

int buscarIndiceUsuario(const Plataforma& plat, int id) {
    for (int i = 0; i < plat.numUsuarios; i++)
        if (plat.usuarios[i].id == id) return i;
    return -1;
}
 
void listarCarritosTodosUsuarios(const Plataforma& plat) {
    cout << "\n\n----------------------------------------------------\n";
    cout << "    PUNTO 1 - LISTADO DE CARRITOS POR USUARIO\n";
    cout << "----------------------------------------------------\n";
    for (int i = 0; i < plat.numUsuarios; i++)
        listarCarritosUsuario(plat.usuarios[i]);
}
 void generarOrdenTXT(const OrdenDeCompra& orden) {
    
    string nombreFactura = "factura_" + to_string(orden.idOrden) + ".txt";
    ofstream archivoVisual(nombreFactura);
    
    if (archivoVisual.is_open()) {
        archivoVisual << "========================================\n";
        archivoVisual << "          TIENDA C++ - FACTURA\n";
        archivoVisual << "========================================\n";
        archivoVisual << "FACTURA NRO: " << orden.idOrden << "\n";
        archivoVisual << "CLIENTE    : " << orden.usuario.nombre << " (ID: " << orden.usuario.id << ")\n";
        archivoVisual << "----------------------------------------\n";
        archivoVisual << left << setw(6) << "CANT" << setw(24) << "DESCRIPCION" << "PRECIO\n";
        archivoVisual << "----------------------------------------\n";
        
        for (int i = 0; i < orden.numProductos; i++) {
            archivoVisual << left << setw(6) << orden.productos[i].cantidad 
                          << setw(24) << orden.productos[i].nombreProducto 
                          << "$" << fixed << setprecision(2) << orden.productos[i].precioUnitario << "\n";
        }
        
        archivoVisual << "----------------------------------------\n";
        archivoVisual << right << setw(30) << "SUBTOTAL: $" << fixed << setprecision(2) << orden.subtotal << "\n";
        archivoVisual << setw(30) << "IMPUESTOS (19%): $" << fixed << setprecision(2) << orden.impuestos << "\n";
        archivoVisual << setw(30) << "ENVIO: $" << fixed << setprecision(2) << orden.envio << "\n";
        archivoVisual << "========================================\n";
        archivoVisual << setw(30) << "TOTAL A PAGAR: $" << fixed << setprecision(2) << orden.total << "\n";
        archivoVisual << "========================================\n";
        archivoVisual << "       ¡Gracias por su compra!\n";
        archivoVisual.close();
    }

    
    ofstream archivoDatos("datos_ordenes.txt", ios::app); 
    
    if (archivoDatos.is_open()) {
        archivoDatos << orden.idOrden << " " 
                     << orden.usuario.id << " "
                     << orden.subtotal << " " 
                     << orden.impuestos << " " 
                     << orden.envio << " " 
                     << orden.total << " "
                     << orden.numProductos << " ";
                     
        // Guardamos solo los IDs y cantidades, el texto no importa para los cálculos
        for (int i = 0; i < orden.numProductos; i++) {
            archivoDatos << orden.productos[i].idProducto << " " << orden.productos[i].cantidad << " ";
        }
        archivoDatos << "\n"; // Salto de línea para la siguiente orden
        archivoDatos.close();
    }
    
    cout << "  [TXT] Factura visual creada: " << nombreFactura << "\n";
    cout << "  [DATOS] Registro guardado en BD oculta (datos_ordenes.txt)\n";
}
void pagarCarrito(Usuario& u, int idCarrito, int& siguienteIdOrden) {
    int idxCarrito = buscarCarritoEnUsuario(u, idCarrito);
    if (idxCarrito == -1) {
        cout << "  [!] Carrito no encontrado.\n"; 
        return;
    }
    
    Carrito& c = u.carritos[idxCarrito];
    
    if (c.pagado) {
        cout << "  [!] El carrito #" << idCarrito << " ya esta pagado.\n"; 
        return;
    }
    if (c.numItems == 0) {
        cout << "  [!] El carrito #" << idCarrito << " esta vacio, no se puede pagar.\n"; 
        return;
    }

    // Llenar los datos de la orden
    OrdenDeCompra orden;
    orden.idOrden = siguienteIdOrden++;
    orden.usuario = u;
    orden.numProductos = c.numItems;
    
    for (int i = 0; i < c.numItems; i++) {
        orden.productos[i] = c.items[i];
    }
    
    // Cálculos matemáticos
    orden.subtotal = calcularTotalCarrito(c);
    orden.impuestos = orden.subtotal * 0.19; // 19% de impuestos
    orden.envio = 15.00;                     // Costo de envío fijo
    orden.total = orden.subtotal + orden.impuestos + orden.envio;

    // Marcar el carrito como pagado
    c.pagado = true; 

    // Generar el TXT llamando a tu otra función
    cout << "\n  --- PROCESANDO PAGO DE CARRITO #" << idCarrito << " ---\n";
    generarOrdenTXT(orden);
    cout << "  [OK] Carrito pagado. Total cobrado: $" << fixed << setprecision(2) << orden.total << "\n";
}

int main() {
    cout << fixed << setprecision(2);
 
    Plataforma plat;
    plat.numProductos = 0;
    plat.numUsuarios  = 0;
 
    int nextCarritoId = 1001;
 
 
    agregarProductoCatalogo(plat, 101, "Laptop Dell Inspiron",   1200.00, 10);
    agregarProductoCatalogo(plat, 102, "Mouse Logitech MX",        45.99, 50);
    agregarProductoCatalogo(plat, 103, "Teclado Mecanico HyperX",  89.99, 30);
    agregarProductoCatalogo(plat, 104, "Monitor Samsung 27",      350.00, 15);
    agregarProductoCatalogo(plat, 105, "Audifonos Sony WH-1000",  249.99, 20);
    agregarProductoCatalogo(plat, 106, "Webcam Logitech C920",     79.99, 25);
 
    cout << "+------------------------------------------------------+\n";
    cout << "|       TRABAJO FINAL - PUNTO 1                       |\n";
    cout << "|  Listar productos del carrito por usuario            |\n";
    cout << "+------------------------------------------------------+\n";
 
    listarCatalogo(plat);
 
    registrarUsuario(plat, 1, "Carlos Perez",  "carlos@email.com");
    registrarUsuario(plat, 2, "Ana Gonzalez",  "ana@email.com");
    registrarUsuario(plat, 3, "Luis Martinez", "luis@email.com");
 
    int idxUsuario, idxCarrito, idxProducto;
 
    cout << "\n--- Operaciones de Carlos ---\n";
    idxUsuario = buscarIndiceUsuario(plat, 1);
 
    int idC1 = crearCarritoUsuario(plat.usuarios[idxUsuario], nextCarritoId);
    int idC2 = crearCarritoUsuario(plat.usuarios[idxUsuario], nextCarritoId);
    crearCarritoUsuario(plat.usuarios[idxUsuario], nextCarritoId); // rechazado
 
    idxCarrito  = buscarCarritoEnUsuario(plat.usuarios[idxUsuario], idC1);
    idxProducto = buscarIndiceProducto(plat, 101);
    agregarProductoCarrito(plat.usuarios[idxUsuario].carritos[idxCarrito], plat.productos[idxProducto], 1);
    idxProducto = buscarIndiceProducto(plat, 102);
    agregarProductoCarrito(plat.usuarios[idxUsuario].carritos[idxCarrito], plat.productos[idxProducto], 2);
    idxProducto = buscarIndiceProducto(plat, 103);
    agregarProductoCarrito(plat.usuarios[idxUsuario].carritos[idxCarrito], plat.productos[idxProducto], 1);
 
    idxCarrito  = buscarCarritoEnUsuario(plat.usuarios[idxUsuario], idC2);
    idxProducto = buscarIndiceProducto(plat, 104);
    agregarProductoCarrito(plat.usuarios[idxUsuario].carritos[idxCarrito], plat.productos[idxProducto], 1);
    idxProducto = buscarIndiceProducto(plat, 106);
    agregarProductoCarrito(plat.usuarios[idxUsuario].carritos[idxCarrito], plat.productos[idxProducto], 1);
 

    cout << "\n--- Operaciones de Ana ---\n";
    idxUsuario = buscarIndiceUsuario(plat, 2);
 
    int idA1 = crearCarritoUsuario(plat.usuarios[idxUsuario], nextCarritoId);
 
    idxCarrito  = buscarCarritoEnUsuario(plat.usuarios[idxUsuario], idA1);
    idxProducto = buscarIndiceProducto(plat, 105);
    agregarProductoCarrito(plat.usuarios[idxUsuario].carritos[idxCarrito], plat.productos[idxProducto], 1);
    idxProducto = buscarIndiceProducto(plat, 102);
    agregarProductoCarrito(plat.usuarios[idxUsuario].carritos[idxCarrito], plat.productos[idxProducto], 1);
    agregarProductoCarrito(plat.usuarios[idxUsuario].carritos[idxCarrito], plat.productos[idxProducto], 2); // acumula
 

    cout << "\n--- Operaciones de Luis ---\n";
    idxUsuario = buscarIndiceUsuario(plat, 3);
 
    int idL1 = crearCarritoUsuario(plat.usuarios[idxUsuario], nextCarritoId);
    int idL2 = crearCarritoUsuario(plat.usuarios[idxUsuario], nextCarritoId);
 
    idxCarrito  = buscarCarritoEnUsuario(plat.usuarios[idxUsuario], idL1);
    idxProducto = buscarIndiceProducto(plat, 103);
    agregarProductoCarrito(plat.usuarios[idxUsuario].carritos[idxCarrito], plat.productos[idxProducto], 2);
    idxProducto = buscarIndiceProducto(plat, 106);
    agregarProductoCarrito(plat.usuarios[idxUsuario].carritos[idxCarrito], plat.productos[idxProducto], 1);
 
    idxCarrito  = buscarCarritoEnUsuario(plat.usuarios[idxUsuario], idL2);
    idxProducto = buscarIndiceProducto(plat, 101);
    agregarProductoCarrito(plat.usuarios[idxUsuario].carritos[idxCarrito], plat.productos[idxProducto], 1);
    eliminarProductoCarrito(plat.usuarios[idxUsuario].carritos[idxCarrito], 101); // prueba eliminar
    idxProducto = buscarIndiceProducto(plat, 104);
    agregarProductoCarrito(plat.usuarios[idxUsuario].carritos[idxCarrito], plat.productos[idxProducto], 2);
    idxProducto = buscarIndiceProducto(plat, 105);
    agregarProductoCarrito(plat.usuarios[idxUsuario].carritos[idxCarrito], plat.productos[idxProducto], 1);
 
 
    cout << "\n\n--- Consulta individual: Carlos Perez ---";
    idxUsuario = buscarIndiceUsuario(plat, 1);
    listarCarritosUsuario(plat.usuarios[idxUsuario]);
 
    listarCarritosTodosUsuarios(plat);
 
    return 0;
}
 
