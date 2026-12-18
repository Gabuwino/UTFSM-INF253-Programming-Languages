import re

def validar_empresa(empresa):
    #tipo de parametro: String
    #tipo de retorno: booliano
    #descripcion: Recibe el nodo de la empresa y revisa si tiene buena sintaxis separandola en nombre, rut y productos
    #             luego transfiere cada parte a distintas funciones para que evaluen cada una detalladamente.
    #             Si todo esta bien retorna True, si algo falla False.
    partes = re.split(r'\.(?=[^\d]*\d)', empresa, maxsplit=2) #el maxsplit es para que no se bugee con los demas puntos
    if len(partes) != 3:
        return False
    n_empresa, rut, lista_produc = partes
    return (validar_nombre(n_empresa.strip()) and validar_rut(rut.strip()) and validar_lista_produccion(lista_produc.strip()))

def validar_nombre(nombre):
    #tipo de parametro: String
    #tipo de retorno: booliano
    #descripcion: Recibe el nombre de la empresa y revisa si esta bien escrito (primera letra mayus y letras gelibles),
    #             si esta bien retorna True, si no retorna False.
    if not nombre[0].isupper():
        return False
    return bool(re.match(r'^[A-Za-z0-9\- ]+$', nombre))

def validar_rut(rut):
    if rut in ruts_procesados:
        output.write(f"{rut} ya se encuentra en la linea de produccion\n")
        return True
    if not re.match(r'^[1-9][0-9]{1,9}-[1-9kK]$', rut):
        return False
    match_obj = re.match(r'^(\d+)-(\d|[kK])$', rut) 
    n_rut = match_obj.group(1) 
    verificador = match_obj.group(2) 

    if verificador.lower() == 'k':
        verificador = 10
    else:
        verificador = int(verificador)
    n_rut = int(n_rut)
    suma = 0
    multiplicador = 2
    while n_rut > 0:
        suma += (n_rut % 10) * multiplicador
        n_rut //= 10
        multiplicador += 1
        if multiplicador == 8:
            multiplicador = 2
    resto = 11 - (suma % 11)
    if resto == 11:
        resto = 0
    # Agregar el RUT actual al conjunto de RUTs procesados
    ruts_procesados.add(rut)
    
    return resto == verificador

def validar_lista_produccion(lista_produccion):
    #tipo de parametro: String
    #tipo de retorno: Lista
    #descripcion: Recibe el string con la lista de productos (todo lo que esta dentro de los []) y separa 
    #             producto por producto para meterlo en una lista y enviarla a revisar a otra funcion,
    #             si todo esta bien retorna True, si no retorna False.
    if not re.match(r'^\[[^\[\]]*\]$', lista_produccion):
        return False
    productos = re.split(r',', lista_produccion[1:-1])
    return (validar_productos(productos))

def validar_productos(productos):
    #tipo de parametro: Lista
    #tipo de retorno: booliano
    #descripcion: Esa es la ultima parte de la validacion y revisa los productos, revisando id, precio y nombres
    #             correctos, la id con las mayus y sintaxis, precio con la puntuacion y el nombre con los simbolos
    #             si esta todo bien retorna True, si no retorna False.
    for producto in productos:
        partes = re.split(r'-', producto, maxsplit=2) #el maxsplit es para que no se bugee con los demas guiones
        if len(partes) != 3:
            return False
        id_p, precio, nom_p = partes
        if not id_p.startswith('#') or not id_p[1:].isalnum() or not id_p[1:].isupper(): #validmos la id
            return False
        if not bool(re.match(r'^\$((\d{1,3}(?:\.\d{3})*|\d+))$', precio)): #validmos el precio
            return False
        if not bool(re.match(r'^[a-z0-9\.\-]+$', nom_p)): #validmos el nombre
            return False
    return True

def validar_venta(linea):
    #tipo de parametro: str
    #tipo de retorno: booliano
    #descripcion: Verifica que este bien escrita la venta si no para enviarla a errors.txt
    partes = re.findall(r'[a-zA-Z0-9#-]+(?:\s+[a-zA-Z0-9#-]+)*', linea)
    partes[1]=partes[1][:-1]
    partes[3]=partes[3][1:]
    if len(partes)==5:
        partes[3] = partes[3]+"."+partes[4] 
        partes.pop()
    if (re.search(r'\.x\d{1}\.[0]\)$',linea)):
        return False
    if len(partes) == 4:
        return True
    return False

def construir_grafo(ventas):
    #tipo de parametro: Archivo
    #tipo de retorno: Grafo
    #descripcion: Crea un grafo en el cual se registra la venta de empresas.
    grafo = {}
    ventas= open("ventas.txt","r")
    for venta in ventas:
        empresas = open("empresas.txt", "r")
        partes2 = re.findall(r'[a-zA-Z0-9#-]+(?:\s+[a-zA-Z0-9#-]+)*', venta)
        for empresa in empresas:
            partes1 = re.split(r'\.(?=[^\d]*\d)', empresa, maxsplit=2)

            if partes2[0] == partes1[0] :
                partes2[0] = partes1[1]
            if partes2[2] == partes1[0] :
                partes2[2] = partes1[1]
            if partes2[0] not in grafo:
                grafo[partes2[0]] = []
            grafo[partes2[0]].append(partes2[2])
    return grafo

def construir_grafo_inverso(grafo):
    #tipo de parametro: Grafo
    #tipo de retorno: Grafo
    #descripcion: Da vuelta el grafo para poder hacer bien el seguimiento.
    grafo_inverso = {}
    for vendedor in grafo:
        for comprador in grafo[vendedor]:
            if comprador not in grafo_inverso:
                grafo_inverso[comprador] = []
            grafo_inverso[comprador].append(vendedor)
    return grafo_inverso

def dfs(grafo, inicio, visitados, ciclo):
    #tipo de parametro1: grafo
    #tipo de parametro2: nodo
    #tipo de parametro3: set
    #tipo de parametro4: set
    #tipo de retorno: Vacio
    #descripcion: Funcion vista en edd dfs, recorre un grafo entregado de manera completa y rapida.
    visitados.add(inicio)
    ciclo.add(inicio)
    if inicio in grafo:
        for vecino in grafo[inicio]:
            if vecino in ciclo:
                ciclo_encontrado = list(ciclo)
                ciclo_encontrado.append(vecino)
                return ciclo_encontrado
            if vecino not in visitados:
                ciclo_encontrado = dfs(grafo, vecino, visitados, ciclo)
                if ciclo_encontrado:
                    return ciclo_encontrado
    ciclo.remove(inicio)
    return None

def encontrar_ciclos(grafo):
    #tipo de parametro: Grafo
    #tipo de retorno: Lista
    #descripcion: Recibe un grafo de ventas y retorna una lista con los ciclos de ventas que se encuentran.
    ciclos = []
    visitados = set()
    for nodo in grafo:
        ciclo = dfs(grafo, nodo, visitados, set())
        if ciclo:
            ciclos.append(ciclo)
    return ciclos

def ver_empresa(linea):
    #tipo de parametro: string
    #tipo de retorno: Vacio
    #descripcion: funcion que muestra en el output un resumen de la empresa (nombre rut y lo que venden)
    nombre, resto = re.split(r'\s+',linea, maxsplit=1)[1::-1]
    nombre= re.sub(r'\n', '',nombre)
    for linea in empresas.readlines():
        n_empresa, rut, lista_produc = re.split(r'\.(?=[^\d]*\d)', linea, maxsplit=2)
        if (nombre == n_empresa) or (nombre == rut):
            productos= re.split(r',', lista_produc[1:-2])
            output.write("VER EMPRESA:\n")
            output.write(f"- {n_empresa}\n")
            output.write(f"- {rut}\n")
            output.write(f"[\n")
            for i in productos:
                output.write(f"{i}\n")
            output.write(f"]\n")
    return 0

def buscar_MP(linea, grafo_ventas):
    #tipo de parametro1: string
    #tipo de parametro2: Grafo
    #tipo de retorno: Vacio
    #descripcion: Funcion que muestra en el output un seguimiento de las ventas de una empresa, por ejemplo si se busca la empresa
    #             pepe que compra jamon, se muestra x output todos los vendedores primos de jamon que llegan hasta pepe.
    nombre_buscar = re.split(r'\s+', linea.strip(), maxsplit=1)[1]
    encontrado = False
    with open("empresas.txt", "r") as empresas:
        for empresa in empresas:
            n_empresa, rut, _ = re.split(r'\.(?=[^\d]*\d)', empresa, maxsplit=2)
            if nombre_buscar == n_empresa or nombre_buscar == rut:
                encontrado = True
                nom = n_empresa
                nom2 = nombre_buscar
                nombre_buscar = rut
                break
    if encontrado:
        es_productor_MP = nombre_buscar not in grafo_ventas or not grafo_ventas[nombre_buscar]
        if not es_productor_MP:
            output.write(f"La empresa {nom2} ya es productor de MP\n")
        else:
            fabricantes = set()
            dfs(grafo_ventas, nombre_buscar, set(), fabricantes)
            productores_MP = {emp for emp in fabricantes if not grafo_ventas.get(emp)}
            productos_MP = []
            with open("empresas.txt", "r") as empresas:
                for empresa in empresas:
                    n_empresa, rut, lista_produc = re.split(r'\.(?=[^\d]*\d)', empresa, maxsplit=2)
                    if n_empresa in productores_MP or rut in productores_MP:
                        productos = re.split(r',', lista_produc[1:-1])
                        for producto in productos:
                            productos_MP.append(f"{producto.strip()} {n_empresa}")
            output.write("BUSCAR MP:\n")
            output.write(f"- {nom}, {nombre_buscar}\n")
            output.write("- [\n")
            for producto in productos_MP:
                output.write(f"{producto}\n")
            output.write("]\n")
    else:
        output.write(f"No existe la empresa con el nombre/Rut dado\n")


#------------------------------------- MAIN -------------------------------------

ruts_procesados = set()
with open("empresas.txt", "r+") as empresas:
    None
with open("input.txt", "r") as inputt , open("empresas.txt", "r+") as empresas, open("ventas.txt", "r+") as ventas , open("output.txt","w") as output , open("errors.txt", "w") as errors:
    for linea in inputt.readlines():
        if  linea[0] == "(" and validar_venta(linea):
            ventas.write(linea)
            grafo_ventas = construir_grafo(ventas)
            grafo_inverso = construir_grafo_inverso(grafo_ventas)
            ciclos = encontrar_ciclos(grafo_inverso)
            if ciclos:
                output.write(f"La venta {ciclos} genera un ciclo\n")
        elif validar_empresa(linea):
            empresas.write(linea)
        elif linea.startswith("ver_empresa"):
            empresas = open("empresas.txt", "r")
            ver_empresa(linea)
        elif linea.startswith("buscar_MP"):
            buscar_MP(linea,grafo_ventas)
        else:
            errors.write(linea)