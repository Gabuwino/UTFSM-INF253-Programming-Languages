#lang scheme

(define (liberar lista_grande) ;Liberacion Prioritaria
  
  (define (aux lista act_nombre minimo)
    (if (null? lista)
        (list act_nombre)
        (let* ((sublista (car lista)) ;se mira el 1er planeta
               (nombre (car sublista)) ;car devuelve el 1er planeta
               (valor (cadr sublista))) ;cadr devuelve el 2do planeta
          (if (< valor minimo) ;hace la comparacion, si no sirve se elimina :'v
              (aux (cdr lista) nombre valor) ;actualiza el valor min y se llama a si misma
              (aux (cdr lista) act_nombre minimo))))) ;se llama a si misma nomas
  
  (if (null? lista_grande)
      '() ;en caso que este vacia (para que sea como en el ejemplo del pdf)
      (let* ((p_sublista (car lista_grande)) ;se mira el 1er planeta
             (p_nombre (car p_sublista)) ;car devuelve el 1er planeta
             (p_valor (cadr p_sublista))) ;cadr devuelve el 2do planeta
        (aux (cdr lista_grande) p_nombre p_valor))))