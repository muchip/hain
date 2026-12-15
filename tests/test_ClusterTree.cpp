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
#include <Hain/src/util/Tictoc.h>

#include <Hain/Clustering>

#define DIM 3
#define NPTS 100000

int main() {
  Hain::Tictoc T;

  Hain::Scalar fill_distance = 0;
  Hain::Scalar separation_radius = HAIN_INF;
  const Hain::Matrix P = Hain::Matrix::Random(DIM, NPTS);
  std::cout
      << "Cluster splitter:                  "
      << Hain::internal::traits<Hain::ClusterTree>::Splitter::splitterName()
      << std::endl;
  T.tic();
  for (auto i = 0; i < 10; ++i) {
    Hain::iVector index_hits(P.cols());
    index_hits.setZero();
    Hain::Index leaf_size = rand() % 200 + 5;
    Hain::ClusterTree CT(P, leaf_size);
    for (auto j = 0; j < P.cols(); ++j) index_hits(CT.indices()[j]) = 1;
    assert(index_hits.sum() == P.cols() && "CT lost indices");
    std::vector<const Hain::ClusterTree *> stack{&CT};
    while (stack.size()) {
      const auto &node = *stack.back();
      stack.pop_back();
      std::set<Hain::Index> pidx(node.indices(),
                                 node.indices() + node.block_size());
      std::set<Hain::Index> cidx;
      for (auto i = 0; i < node.nSons(); ++i) {
        cidx.insert(node.sons(i).indices(),
                    node.sons(i).indices() + node.sons(i).block_size());
        stack.push_back(&node.sons(i));
      }
      assert((!node.nSons() || pidx == cidx) &&
             "parent indices != union of sons");
    }
  }
  T.toc("construction of 10 cluster trees: ");
  return 0;
}
