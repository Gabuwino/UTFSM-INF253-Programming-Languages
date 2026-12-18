% Casos base

distManhattan(punto(X1, Y1), punto(X2, Y2), R) :-
    R is (abs(X1 - X2) + abs(Y1 - Y2)).

minDistManhattan(_, [], inf):- !. % en caso de que sea vacia


% Funcion recursiva: 
% 
% P es el punto entregado
% P1 es el "car" de la lista
% Pc es la cola
% R es la distancia (Manh)
% R1 Es el R actual
% R2 es el R del Pc (recursivo)


minDistManhattan(P, [P1|Pc], Min) :-
    distManhattan(P, P1, R1),
    minDistManhattan(P, Pc, R2), % llamada recursiva
    Min is min(R1, R2). % entrega el minimo mas minimo :v

% no se que mas explicar xd me enrede mucho con las variables