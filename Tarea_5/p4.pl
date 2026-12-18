% Grafo:
%%%%%%%%%%%%%%%%%%%%%

camino(s, p1, 1).
camino(s, p2, 8).
camino(p1, p3, 5).
camino(p2, p7, 2).
camino(p2, p11, 1).
camino(p3, p4, 6).
camino(p3, p7, -2).
camino(p3, p8, 9).
camino(p4, p5, -5).
camino(p5, p6, 2).
camino(p6, jefe, 4).
camino(p7, p8, 10).
camino(p7, p9, 2).
camino(p8, p5, -1).
camino(p8, p6, 5).
camino(p8, p9, -9).
camino(p9, p10, -7).
camino(p10, p6, 2).
camino(p10, jefe, 1).
camino(p11, p12, -12).
camino(p12, p9, 2).

%%%%%%%%%%%%%%%%%%%%%


caminosDeFuerzas(I, O, R) :-
    dfs(s, I, O, [], R).


% Caso base

caminosDeFuerzas(I, O, R) :-
    dfs(s, I, O, [], R),    % esa lista vacia funcionara como cola en el dfs
    reverse(R, CaminoReverso),
    CaminoReverso = R. 

dfs(jefe, FuerzaAct, O, Camino, CaminoFinal) :-    % lo hice con dfs pq no se me ocurre otra manera xd
    FuerzaAct >= O, % Verificar si la fuerza >0
    reverse(Camino, CaminoFinal). % Invertir el camino pq ta al reves xd


% Funcion recursiva


dfs(NodoAct, FuerzaAct, O, Camino, CaminoFinal) :-
    camino(NodoAct, NodoSig, Pts),
    Fuerza2 is (FuerzaAct + Pts),
    Fuerza2 > 0,    % ver si funciona el camino
    dfs(NodoSig, Fuerza2, O, [NodoSig | Camino], CaminoFinal). % si funciona sigue buscando


% Me quiero matar no se como hacer para que me imprima todos los caminos aaaaaaaa :'v aunque igual funciona