#lang scheme

;Descifrar clave secreta

(define (descifrar_simple sms func)
  (define (aux fila funcion); Función aux para procesar una fila y calcular su dígito
    (let* ((m (length fila)) ; toma una fila 
           (suma (apply + (map funcion fila))))
      ; apply lo saque de https://man.scheme.org/ y por lo que vi si sigue la programacion funcional
      (modulo (floor (/ suma m)) 10))) ;calcula el coso que aparece en el pdf
  (define (aux-todas filas funcs); Otra funcion aux que repite pero en cada fila
    (if (null? filas)
        '() ;en caso que este vacia para que sea como en el ejemplo del pdf
        (cons (aux (car filas) (car funcs)) ; crea la lista descifrada
              (aux-todas (cdr filas) (cdr funcs)))))
  (aux-todas sms func)) ; Se llama recursivamente, recursion multiple anidada creo que era



(define (descifrar_cola sms func)
  (define (aux fila funcion)
    (let* ((m (length fila))
           (suma (apply + (map funcion fila))))
      (modulo (floor (/ suma m)) 10)))
  ;Hasta aqui igual que la funcion simple, pero ahora se hace de cola añadiendo una lista acomulable
  (define (aux_todas filas funcs resultado)
    (if (null? filas)
        (reverse resultado) ;el reverse porque el acomulador añade de der a izq
        (aux_todas (cdr filas)(cdr funcs)(cons (aux (car filas) (car funcs)) resultado))));(esta parte me costo caleta :'v)
  
  ; Llamar a la función recursiva de cola con las filas, funciones y un acumulador inicial
  (aux_todas sms func '())) ; Se llama recursivamentecon las filas, func y el acumulador