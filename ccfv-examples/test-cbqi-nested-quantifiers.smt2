;; ./build/bin/cvc5 --ccfv=backtracking -t ccfv -t ccfv-debug -t ccfv-solver ccfv-examples/test-cbqi-nested-quantifiers.smt2
(set-logic UF)
(declare-sort U 0)

(declare-fun f (U) U)
(declare-fun g (U) U)
(declare-fun h (U) U)

(declare-const a U)
(declare-const b U)
(declare-const c U)

(assert (= (f a) (g b)))
(assert (= (h a) b))
(assert (= (f a) (f c)))

(assert (forall ((x U))
  (or (not (= (f x) (g b)))
      (forall ((y U)) (not (= (f y) (g (h x)))))
      (not (= (h x) b)))))

(check-sat)
