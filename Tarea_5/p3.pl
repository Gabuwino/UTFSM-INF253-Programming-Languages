% Grafo:
%%%%%%%%%%%%%%%%%%%%%

camino(p11, p12).
camino(p12, p13).
camino(p13, p14).
camino(p14, p15).
camino(p15, p25).
camino(p25, m).

camino(p11, p21).
camino(p21, p31).

camino(p13, p23).
camino(p23, p33).
camino(p33, p34).
camino(p34, m).

%%%%%%%%%%%%%%%%%%%%%

% Caso base

verificar(S) :- % caso donde se llegue a la meta
    camino(S, m), !.

verificar(m) :- !. % caso donde seamos la meta


% Funcion recursiva (simple):

verificar(S) :-
    camino(S, S1),
    verificar(S1).

% son 6 lineas de codigo xd no se si es necesario explicarlas