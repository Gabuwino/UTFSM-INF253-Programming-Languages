#lang scheme


(define (catalan_simple n) ;Numero de Catalan simple
  (if (= n 0)
      1 ;simple, no creo que necesite explicacion
      (* (/ (* 2 (- (* 2 n) 1)) (+ n 1))(catalan_simple (- n 1))))) ;como es recursion simple, se mete todo aqui nomas



(define (catalan_cola n) ;Numero de Catalan cola
  (define (catalan-aux n acumulador) ;creamos un acumulador para no llenar la pila
    (if (= n 0)
        acumulador ;retornamos el valor
        (catalan-aux (- n 1) (* (/ (* 2 (- (* 2 n) 1)) (+ n 1)) acumulador))))(catalan-aux n 1)) ;calculamos de cola


;perdon si el codigo se me va mucho a la derecha xd