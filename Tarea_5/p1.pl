% Casos base

minimo([X], X):- !.
maximo([X], X):- !.
obtenerRango([], 0):- !. 


% Recursiones
% M es el min o el max
% M1 es el min o max actual
% Xc es la cola

minimo([X|Xc], M) :-
    minimo(Xc, M1),
    M is min(X, M1). % cuando Xc ya no exista, tomara el caso base

maximo([X|Xc], M) :-
    maximo(Xc, M1),
    M is max(X, M1). % cuando Xc ya no exista, tomara el caso base

obtenerRango(L, R) :-
    minimo(L, Min),
    maximo(L, Max),
    R is Max - Min. % si la lista no es vacia