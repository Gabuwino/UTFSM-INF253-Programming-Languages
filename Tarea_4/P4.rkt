#lang scheme

(define (stratatree secuencia arbol) ;StrataTree
  (define (buscar_combi combi nodo) ;definimos la busqueda recursiva
    (cond
      ((null? combi) nodo) ;en caso de que no hayan mas hijos
      ((not (list? nodo)) #f) ;tambien en caso de que no sea una lista, retornar falso
      ((equal? (car combi) (car nodo)) ;recorremos los hijos de los nodos
        (let ((hijos (cdr nodo))) ;en caso de encontrar parte d la secuencia:
          (let ciclo ((hijos hijos)) ; se llama recursivamente para ver los hijos de los hijos
            (cond
              ((null? hijos) #f)
              ((buscar_combi (cdr combi) (car hijos)))
              (else (ciclo (cdr hijos))))))) ;en caso de no encontrar, va al hijo siguiente
      (else (ormap (lambda (x) (buscar_combi combi x)) nodo)))) ;ormap aplica lambda en todos los hijos
  
  (let ((resultado (buscar_combi secuencia arbol)));se llama a si misma :v
    (if (and (list? resultado) (= 1 (length resultado)));esto es para que no retorne en caso de secuencia incompleta
        resultado
        #f))); a :v