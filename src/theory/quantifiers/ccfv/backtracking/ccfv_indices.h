/******************************************************************************
 * This file is part of the cvc5 project.
 *
 * Copyright (c) 2009-2026 by the authors listed in the file AUTHORS
 * in the top-level source directory and their institutional affiliations.
 * All rights reserved.  See the file COPYING in the top-level source
 * directory for licensing information.
 * ****************************************************************************
 *
 * Indices over the equality engine E used by CCFV: representatives by type,
 * applications by operator and representative, and (lazy) disequalities.
 */

#ifndef CVC5__THEORY__QUANTIFIERS__CCFV_INDICES_H
#define CVC5__THEORY__QUANTIFIERS__CCFV_INDICES_H

#include <functional>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "expr/node.h"
#include "expr/type_node.h"
#include "util/hash.h"

namespace cvc5::internal {
namespace theory {

namespace eq {
class EqualityEngine;
}

namespace quantifiers {
namespace ccfv {

using NodePairHash =
    PairHashFunction<Node, Node, std::hash<Node>, std::hash<Node>>;

/**
 * Indices over the equality engine E used by backtracking CCFV to enumerate
 * candidate terms for a literal without scanning E. They are built once from
 * E; applications with the same signature (function and representatives of
 * the arguments) are indexed only once, since they are congruent.
 */
class CcfvIndices
{
 public:
  /**
   * @param ee The equality engine to index.
   * @param isRelevant (optional) ground terms for which it returns false are
   * not indexed (as TermDb does); by default every term of E is indexed.
   */
  CcfvIndices(eq::EqualityEngine* ee,
              const std::function<bool(TNode)>& isRelevant = nullptr);
  /** Representatives disequal to t in E; computed lazily and cached. */
  const std::vector<Node>& getDiseqs(TNode t) const;
  /** Representatives of the classes that contain an application of f. */
  const std::vector<Node>& getReps(TNode f) const;
  /** Representatives of all the classes of type tn. */
  const std::vector<Node>& getRepsOfType(TypeNode tn) const;
  /** All indexed applications of f. */
  const std::vector<Node>& getApps(TNode f) const;
  /** Indexed applications of f whose class representative is t. */
  const std::vector<Node>& getApps(TNode f, TNode t) const;
  /** Some term of type tn, used when E has no class of that type. */
  Node fallbackForType(const TypeNode& tn) const;

 private:
  eq::EqualityEngine* d_ee;
  /** Representatives by type. */
  std::unordered_map<TypeNode, std::vector<Node>> repsByType;
  /** Applications by function. */
  std::unordered_map<Node, std::vector<Node>> allApps;
  /** Disequal representatives by representative (lazy, see diseqsDone). */
  mutable std::unordered_map<Node, std::vector<Node>> diseqs;
  mutable std::unordered_set<Node> diseqsDone;
  /** Applications by (function, representative of the application). */
  std::unordered_map<std::pair<Node, Node>, std::vector<Node>, NodePairHash>
      apps;
  /** Representatives by function (classes containing an application). */
  std::unordered_map<Node, std::vector<Node>> reps;
  /** Cache for fallbackForType. */
  mutable std::unordered_map<TypeNode, Node> fallbackTermCache;

  static const std::vector<Node> s_empty;
};

}  // namespace ccfv
}  // namespace quantifiers
}  // namespace theory
}  // namespace cvc5::internal

#endif
