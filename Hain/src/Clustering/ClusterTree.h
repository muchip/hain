// This file is part of the Hain package.
//
// Copyright (c) 2026, Michael Multerer
//
// All rights reserved.
//
// This source code is subject to the GNU Affero General Public License v3.0
// license and without any warranty, see <https://github.com/muchip/hain>
// for further information.
//
#ifndef HAIN_CLUSTERING_CLUSTERTREE_H_
#define HAIN_CLUSTERING_CLUSTERTREE_H_

namespace Hain {

struct ClusterTreeNode : public ClusterTreeNodeBase<ClusterTreeNode> {};

namespace internal {
template <>
struct traits<ClusterTree> {
  typedef ClusterTreeNode Node;
  typedef ClusterSplitter::CardinalityBisection Splitter;
};
}  // namespace internal

/**
 *  \ingroup Clustering
 *  \brief The ClusterTree class manages cluster trees for point sets in
 *         arbitrary dimensions. We always use a binary tree which can
 *         afterwards always be recombined into an 2^n tree.
 */
struct ClusterTree : public ClusterTreeBase<ClusterTree> {
  typedef ClusterTreeBase<ClusterTree> Base;
  // make base class methods visible
  using Base::appendSons;
  using Base::bb;
  using Base::block_id;
  using Base::derived;
  using Base::indices;
  using Base::indices_begin;
  using Base::is_root;
  using Base::level;
  using Base::node;
  using Base::nSons;
  using Base::sons;
  using initializer = internal::ClusterTreeInitializer<ClusterTree>;
  //////////////////////////////////////////////////////////////////////////////
  // constructors
  //////////////////////////////////////////////////////////////////////////////
  ClusterTree() {}
  ClusterTree(const Matrix &P, Index min_csize = 1) { init(P, min_csize); }
  //////////////////////////////////////////////////////////////////////////////
  // implementation of init
  //////////////////////////////////////////////////////////////////////////////
  void init(const Matrix &P, Index min_csize = 1) {
    initializer::init(*this, min_csize, P);
  }
};

}  // namespace FMCA
#endif
