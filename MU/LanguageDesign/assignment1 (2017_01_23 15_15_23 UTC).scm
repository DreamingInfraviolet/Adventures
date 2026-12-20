#lang scheme

;;; Add macros to Scheme interpreter.
`
;;; Option One:
(define xxx 0)

(define eval-cond
  (λ (e env)
    (if (null? e)
        ;; No condition met, return nothing
        '()
        (let ((row (car e)) (rest (cdr e)))
          (let ((left (car row)) (right (cadr row)))
            (if (or (equal? left 'else) (eval_ left env))
                (eval_ right env)
                (eval-cond rest env)))))))

(define eval_ADD-MACROS-ONE-UGLY
  (λ (e env)
    (cond ((symbol? e) (lookup-var e env))
          ((not (list? e)) e) ; non-list non-symbol is self-evaluatory
          ;; special forms go here:
          ((equal? (car e) 'λ)		; (λ VARS BODY)
           (let ((vars (cadr e)) (body (caddr e)))
             (list '%closure vars body env)))
          ((equal? (car e) 'if)
           (eval_ (if (eval_ (cadr e) env) (caddr e) (cadddr e)) env))
          ((equal? (car e) 'quote) (cadr e))
          ;; Add More Macros Here:
          ((equal? (car e) 'let) (eval_ (caddr e) (append env (cadr e))))
          ((equal? (car e) 'cond) (eval-cond (cdr e) env))
          ((equal? (car e) 'and) (if (eval_ (cadr e) env)
                                     (let ((b (eval_ (caddr e) env)))
                                       (if b b #f))
                                     #f))
          ((equal? (car e) 'or)  (let ((a (eval_ (cadr e) env)))
                                   (if a a (eval_ (caddr e) env))))
          ;; otherwise must be regular function call
          (else (let ((eeoe (map (λ (e0) (eval_ e0 env)) e)))
                  (apply_ (car eeoe) (cdr eeoe)))))))

;;; Ick: not modular.

;;; Option Two:

(define eval_ (λ (e env) (eval-core (de-sugar e) env)))

(define eval-core
  (λ (e env)
    (cond ((symbol? e) (lookup-var e env))
          ((not (list? e)) e) ; non-list non-symbol is self-evaluatory
          ;; special forms go here:
          ((equal? (car e) 'λ)		; (λ VARS BODY)
           (let ((vars (cadr e)) (body (caddr e)))
             (list '%closure vars body env)))
          ((equal? (car e) 'quote) (cadr e))
          ;; No macros here, assume already expanded away.
          ;; otherwise must be regular function call
          (else (let ((eeoe (map (λ (e0) (eval-core e0 env)) e)))
                  (apply_ (car eeoe) (cdr eeoe)))))))

(define de-sugar
  (λ (e)
    (cond ((not (pair? e)) e)
          (else (let ((f (car e)))
                  (cond ((equal? f 'λ)
                         ;; If it's a lambda, desugar the inside
                         (list 'λ (cadr e) (de-sugar (caddr e))))
                        ;; macros:
                        ;; Fetch map element and evaluate function with list as input
                        ((assoc f macro-alist)
                         ;; Instead of this:
                         ;;  ((cadr (assoc f macro-alist)) e)
                         ;; can write this:
                         => (λ (x) (de-sugar ((cadr x) e))))
                        ;; regular function call:
                        (else (map de-sugar e))))))))

(define macro-alist
  `((and ,(λ (e)
            ;; (and A B) -> (if A B #f)
            ;; (and A B C ...) -> (if A (and B C ...) #f)
            ;; (and A) -> A
            ;; (and) -> #t
            (let ((forms (cdr e)))
              (cond ((null? forms) '#t)
                    ((null? (cdr forms)) (car forms))
                    ;; ,@(...) is like ,(...) but does not place result into a list... or something
                    (else `(if ,(car forms) (and ,@(cdr forms)) #f))))))
    (or ,(λ (e)
           ;; (or A B) -> (if A A B)
           ;; (or A B C ...) -> (if A A (or B C ...))
           ;; (or A) -> A
           ;; (or) -> #f
           (let ((forms (cdr e)))
             (cond ((null? forms) '#f)
                   ((null? (cdr forms)) (car forms))
                   (else `(if ,(car forms) ,(car forms) (or ,@(cdr forms))))))))
    (let ,(λ (e)
            ;; let ((a b) (c d) ...) (body) -> ((λ (a) (let ((c d) (body))) (b))
            ;;;  (de-sugar '(let ((a 1)) (a)))
            (let ((bindings (cadr e)) (body (caddr e)))
              (if (or (null? bindings) (null? (car bindings)))
                  body
                  ;(car (car bindings))))))
                  `((λ (,(car (car bindings))) (let (,@(cdr bindings)) ,body)) ,(cadr (car bindings)))))))
    (cond ,(λ (e)
             ;; (cond (a b) (else e)) -> (if a b (cond (else e)))
             ;; (cond (else e)) -> e
             (let ((forms (cdr e)))
               (cond
                 ;; If no input to cond
                 ((empty? forms) #f)
                 ;; If one left but not pair
                 ((and (empty? (cdr forms)) (empty? (cdr (car forms))))
                  (car (car forms)))
                 ;; If only one pair left
                 ((empty? (cdr forms))
                  (let ((fst (car (car forms))))
                    (if (or (equal? fst 'else) fst)
                        (car (cdr (car forms)))
                        #f)))
                 ;; If multiple pairs left
                 (else `(if ,(car (car forms)) ,(cadr (car forms)) (cond ,@(cdr forms))))))))
    (if ,(λ (e) (let ((guard (cadr e))
                      (then-part (caddr e))
                      (else-part (cadddr e)))
                  ;; Sugar to write this more conveniently:
                  ;; (list (list '%if
                  ;; 	       guard
                  ;; 	       (list 'λ '() then-part)
                  ;; 	       (list 'λ '() else-part)))
                  ;; use (quasiquote e), aka: `e
                  ;; (quasiquote ((%if (unquote guard)
                  ;;                   (λ () (unquote then-part))
                  ;;                   (λ () (unquote else-part)))))
                  ;; which itself can be abbreviated:
                  `((%if ,guard (λ () ,then-part) (λ () ,else-part))))))
    ))

;;; Copied from prev lecture:

(define apply_
  (λ (f args)
    (cond ((procedure? f) (apply f args))
          ((equal? (car f) '%closure)
           (let ((vars (cadr f))
                 (body (caddr f))
                 (env (cadddr f)))
             (eval_ body (append (map list vars args) env))))
          (else (error "error: call to non-procedure" f)))))

(define lookup-var
  (λ (s env)
    (cadr (or (assoc s env)
              (assoc s global-variable-alist)
              (error "error: unbound variable" s)))))

(define global-variable-alist
  (list (list 'pi pi)
        (list 'e (exp 1))
        (list '+ +) (list '* *) (list '- -)
        (list 'sin sin)
        (list '%if (λ (g a b) (if g a b)))
        (list 'car car) (list 'cdr cdr) (list 'cons cons) (list 'list list)
        ))


(define mark-tail-calls
  (λ (e) (mark-tail-calls-core e 0)))

(define mark-tail-calls-core
  (λ (e magicNumber)
    (if (null? e)
        (list)
        (let ((fst (car e)) (snd (cdr e)))
          (cond
            ;; Symbol or number
            ((and (null? snd) (or (symbol? fst) (number? fst))) fst)
            ;; If
            ((equal? fst 'if)
             (let ((guard (car snd)) (tr (cadr snd)) (fs (caddr snd)))
               `(if ,(mark-tail-calls-core guard (+ magicNumber 2)) ,(mark-tail-calls-core tr (+ magicNumber 1)) ,(mark-tail-calls-core fs (+ magicNumber 1)))))
            ;; Function call
            (else
             `(,(if (equal? magicNumber 1) 'tail-call 'non-tail-call) ,fst ,@(map (λ (x) (mark-tail-calls-core (if (list? x) x (list x)) (+ magicNumber 1))) snd))))))))