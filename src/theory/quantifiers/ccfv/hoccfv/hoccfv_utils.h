/******************************************************************************
 * This file is part of the cvc5 project.
 *
 * Copyright (c) 2009-2026 by the authors listed in the file AUTHORS
 * in the top-level source directory and their institutional affiliations.
 * All rights reserved.  See the file COPYING in the top-level source
 * directory for licensing information.
 * ****************************************************************************
 *
 * Utilities for HOCCFV: the union-finds used by the preprocessing and by the
 * floaters analysis, and the computation of which variable classes are
 * floaters.
 */

#ifndef CVC5__THEORY__QUANTIFIERS__HOCCFV_UTILS_H
#define CVC5__THEORY__QUANTIFIERS__HOCCFV_UTILS_H

#include <map>
#include <memory>
#include <vector>

#include "expr/node.h"

namespace cvc5::internal {
namespace theory {

namespace eq {
class EqualityEngine;
}

namespace quantifiers {
namespace ccfv {

/**
 * Union-find over terms used by the HOCCFV preprocessing to merge variables
 * (and ground terms) equated by trivial assignments `x ≃ u`.
 */
class PreprocessingUnionFind
{
 public:
  PreprocessingUnionFind() = default;

  Node find(TNode x);
  /**
   * Merges the classes of x and y. A ground representative is always kept as
   * the representative of the merged class.
   * @return False if both classes have (distinct) ground representatives.
   */
  bool merge(TNode x, TNode y);

 private:
  std::map<Node, Node> d_representative;
  std::map<Node, size_t> d_rank;
};

/**
 * Union-find over the variables of L used to compute floaters. Besides the
 * representative, each class stores up to two children (u1, u2) taken from a
 * literal `x ≃ u1 u2` of the class, so that congruence can be propagated:
 * merging two classes that both have a child at the same position requires
 * merging those children too.
 */
class FloatersUnionFind
{
 public:
  FloatersUnionFind() = default;
  FloatersUnionFind(const std::vector<Node>& xs);

  Node find(TNode x);
  /**
   * Merges the classes of x and y. The pairs of children that must be merged
   * as a consequence (congruence) are appended to `toMerge`; the caller is
   * responsible for processing them.
   */
  void merge(TNode x, TNode y, std::vector<std::pair<Node, Node>>& toMerge);
  bool areEquivalent(TNode x, TNode y);

  /** Child at position `index` (0 or 1) of the class `rep`, or null. */
  Node getChild(TNode rep, size_t index) const;
  void setChild(TNode rep, size_t index, TNode x);

 private:
  std::map<Node, Node> d_representative;
  std::map<Node, Node> d_child[2];
};

/**
 * Computes which variable classes of L are floaters, i.e. whose value is not
 * forced to be a ground term of E. A class is a floater unless it has a
 * ground child, a child of a different type, or it is in a cycle of the
 * dependency graph (x depends on its children). The three steps below must
 * be called in this order, before querying `isFloatable`.
 */
class HoccfvUtils
{
 public:
  HoccfvUtils(const std::vector<Node>& freeVars, const std::vector<Node>& lits);
  ~HoccfvUtils() = default;

  /** Merges the classes of variables that are congruent through L. */
  void computeFloaterEquivalences();
  /** Marks as non-floatable the classes with ground or mistyped children. */
  void applyGroundOrTypeConstraints();
  /** Marks as non-floatable the classes in a cycle (Tarjan's SCC). */
  void computeFloaterDependencyGraph();

  const FloatersUnionFind* getDsu() const { return d_dsu.get(); }
  FloatersUnionFind* getDsu() { return d_dsu.get(); }

  /** Whether the class of var is a floater (false for unknown variables). */
  bool isFloatable(TNode var)
  {
    Node root = d_dsu->find(var);
    auto it = d_floatable.find(root);
    return (it != d_floatable.end()) ? it->second : false;
  }

  /** Ground child at position `index` of the class `rep`, or null. */
  Node getGround(TNode rep, size_t index) const;
  void setGround(TNode rep, size_t index, TNode x);

 private:
  std::unique_ptr<FloatersUnionFind> d_dsu;
  std::vector<Node> d_freeVars;
  std::vector<Node> d_lits;
  std::map<Node, bool> d_floatable;
  std::map<Node, Node> d_ground[2];
};

}  // namespace ccfv
}  // namespace quantifiers
}  // namespace theory
}  // namespace cvc5::internal

#endif
