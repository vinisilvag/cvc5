/******************************************************************************
 * This file is part of the cvc5 project.
 *
 * Copyright (c) 2009-2026 by the authors listed in the file AUTHORS
 * in the top-level source directory and their institutional affiliations.
 * All rights reserved.  See the file COPYING in the top-level source
 * directory for licensing information.
 * ****************************************************************************
 *
 * HOCCFV solver: E-ground (dis)unification for HOL via a SAT encoding.
 */

#ifndef CVC5__THEORY__QUANTIFIERS__HOCCFV_SOLVER_H
#define CVC5__THEORY__QUANTIFIERS__HOCCFV_SOLVER_H

#include <map>
#include <unordered_map>
#include <utility>
#include <vector>

#include "expr/node.h"
#include "expr/node_algorithm.h"
#include "smt/env_obj.h"

namespace cvc5::internal {
namespace theory {

namespace eq {
class EqualityEngine;
}

namespace quantifiers {

/**
 * CCFV solver based on a reduction of E-ground (dis)unification to
 * propositional SAT.
 */
class HoccfvSolver : protected EnvObj
{
 public:
  HoccfvSolver(Env& env);
  ~HoccfvSolver() = default;

  /**
   * @param freeVars The free variables in L (the quantified variables).
   * @param lits The set of equational literals L to satisfy.
   * @param ee The equality engine representing the ground context E.
   * @param substitutions Output: solutions, index-by-index with `freeVars`.
   * @return True if at least one solution was found, false otherwise.
   */
  bool solve(const std::vector<Node>& freeVars,
             const std::vector<Node>& lits,
             eq::EqualityEngine* ee,
             std::vector<std::vector<Node>>& substitutions);

 private:
  Node normalizePredicate(TNode lit);

  bool isPreprocessed(const std::vector<Node>& lits, eq::EqualityEngine* ee);

  bool normalize(std::vector<Node>& lits, eq::EqualityEngine* ee);

  Node flat(std::vector<Node>& lits, Node lit);
  bool flatten(std::vector<Node>& lits, bool* unsat);

  bool removeGroundLiterals(std::vector<Node>& lits,
                            eq::EqualityEngine* ee,
                            bool* unsat);
  bool removeTrivialAssignments(std::vector<Node>& lits, bool* unsat);

  bool preprocess(std::vector<Node>& lits, eq::EqualityEngine* ee);

  /**
   * Variables eliminated by preprocessing as (x, t), in elimination order. A
   * solution for x is the value of t, so they must be reconstructed in
   * reverse order since t may contain variables eliminated later.
   */
  std::vector<std::pair<Node, Node>> d_eliminated;
  std::vector<Node> d_flatVars;
  std::unordered_map<Node, Node> d_flatMemo;

  std::map<std::pair<Node, Node>, Node> d_pNodes;
  std::map<Node, Node> d_qNodes;
  Node getPVar(TNode x, TNode rep)
  {
    auto it = d_pNodes.find({x, rep});
    if (it != d_pNodes.end())
    {
      return it->second;
    }
    NodeManager* nm = nodeManager();
    Node v = nm->mkDummySkolem("P_" + x.toString() + "_" + rep.toString(),
                               nm->booleanType());
    d_pNodes[{x, rep}] = v;
    return v;
  }

  Node getQVar(TNode x)
  {
    auto it = d_qNodes.find(x);
    if (it != d_qNodes.end())
    {
      return it->second;
    }
    NodeManager* nm = nodeManager();
    Node v = nm->mkDummySkolem("Q_" + x.toString(), nm->booleanType());
    d_qNodes[x] = v;
    return v;
  }

  void registerGroundTermsFromL(const std::vector<Node>& lits,
                                eq::EqualityEngine* ee);

  std::map<Node, std::vector<std::pair<Node, Node>>> computeSignatures(
      eq::EqualityEngine* ee);

  static bool isSimple(TNode t)
  {
    return t.getKind() == Kind::BOUND_VARIABLE || !expr::hasBoundVar(t);
  }

  static bool isFlat(TNode lit)
  {
    switch (lit.getKind())
    {
      case Kind::EQUAL:
      {
        TNode l = lit[0], r = lit[1];
        if (isSimple(l) && isSimple(r))
        {
          return true;
        }
        if (isSimple(l) || isSimple(r))
        {
          TNode app = isSimple(l) ? r : l;
          return app.getKind() == Kind::HO_APPLY && app.getNumChildren() == 2
                 && isSimple(app[0]) && isSimple(app[1]);
        }
        return false;
      }
      case Kind::NOT:
      {
        return lit[0].getKind() == Kind::EQUAL && isSimple(lit[0][0])
               && isSimple(lit[0][1]);
      }
      default: return false;
    }
  }

  static bool isFlattenable(TNode t)
  {
    if (isSimple(t)) return true;
    return t.getKind() == Kind::HO_APPLY && isFlattenable(t[0])
           && isFlattenable(t[1]);
  }
};

}  // namespace quantifiers
}  // namespace theory
}  // namespace cvc5::internal

#endif
