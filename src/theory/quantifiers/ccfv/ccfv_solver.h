/******************************************************************************
 * This file is part of the cvc5 project.
 *
 * Copyright (c) 2009-2026 by the authors listed in the file AUTHORS
 * in the top-level source directory and their institutional affiliations.
 * All rights reserved.  See the file COPYING in the top-level source
 * directory for licensing information.
 * ****************************************************************************
 *
 * Congruence Closure with Free Variables (CCFV) solver for E-ground
 * (dis)unification.
 */

#ifndef CVC5__THEORY__QUANTIFIERS__CCFV_SOLVER_H
#define CVC5__THEORY__QUANTIFIERS__CCFV_SOLVER_H

#include <vector>

#include "expr/node.h"
#include "options/quantifiers_options.h"
#include "smt/env_obj.h"
#include "theory/quantifiers/ccfv/backtracking/ccfv_backtracking_solver.h"
#include "theory/quantifiers/ccfv/backtracking/ccfv_indices.h"
#include "theory/quantifiers/ccfv/hoccfv/hoccfv_solver.h"

namespace cvc5::internal {
namespace theory {

namespace eq {
class EqualityEngine;
}

namespace quantifiers {

/**
 * Solver for E-ground (dis)unification using Congruence Closure with Free
 * Variables (CCFV).
 *
 * Given a set of equational literals L containing free variables and an
 * equality engine E (representing ground equalities/disequalities), CCFV solves
 * the problem of finding substitutions sigma such that E |= L sigma.
 *
 * Supports two backend solving modes:
 * 1. Backtracking CCFV
 * 2. HOCCFV (SAT encoding)
 */
class CcfvSolver : protected EnvObj
{
 public:
  CcfvSolver(Env& env);
  ~CcfvSolver() = default;

  /**
   * Solves the E-ground (dis)unification problem: finds substitutions sigma
   * such that E |= L sigma.
   *
   * @param mode Which solver to use: backtracking CCFV or HOCCFV (SAT
   * encoding).
   * @param freeVars The free variables in L (the quantified variables).
   * @param lits The set of equational literals L to satisfy.
   * @param ee The equality engine representing the ground context E.
   * @param indices Indices over E (used by backtracking CCFV only).
   * @param substitutions Output: vector of solutions, where each solution is a
   *                  vector of terms corresponding index-by-index to
   *                  `freeVars`.
   * @return True if at least one solution was found, false otherwise.
   */
  bool solve(options::CcfvMode mode,
             const std::vector<Node>& freeVars,
             const std::vector<Node>& lits,
             eq::EqualityEngine* ee,
             const ccfv::CcfvIndices& indices,
             std::vector<std::vector<Node>>& substitutions);

  /** Search nodes of the last call to solve (0 in HOCCFV mode). */
  uint64_t getLastNodeCount() const { return d_lastNodes; }

 private:
  uint64_t d_lastNodes = 0;

  /** Backtracking CCFV solver. */
  CcfvBacktrackingSolver d_backtrackingSolver;

  /** SAT-encoded CCFV solver. */
  HoccfvSolver d_hoccfvSolver;
};

}  // namespace quantifiers
}  // namespace theory
}  // namespace cvc5::internal

#endif
