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
////////////////////////////////////////////////////////////////////////////////
#include <pybind11/eigen.h>
#include <pybind11/pybind11.h>
////////////////////////////////////////////////////////////////////////////////
#include <Hain/Clustering>
////////////////////////////////////////////////////////////////////////////////
namespace py = pybind11;

namespace Hain {
namespace python {
/**
 *  \brief returns the indices of the points in cluster order
 **/
Hain::iVector indices(const Hain::ClusterTree &tree) {
  return Hain::Map<const Hain::iVector>(tree.indices(), tree.block_size());
}

/**
 *  \brief returns the level of each cluster in the order of the tree iterator
 **/
Hain::iVector levels(const Hain::ClusterTree &tree) {
  std::vector<Hain::Index> lvls;
  for (const auto &node : tree) lvls.push_back(node.level());
  return Hain::Map<const Hain::iVector>(lvls.data(), lvls.size());
}

}  // namespace python
}  // namespace Hain
////////////////////////////////////////////////////////////////////////////////
PYBIND11_MODULE(hain, m) {
  using namespace Hain::python;
  m.doc() = "pybind11 Hain plugin";  // optional module docstring
  //////////////////////////////////////////////////////////////////////////////
  // ClusterTree
  //////////////////////////////////////////////////////////////////////////////
  py::class_<Hain::ClusterTree> ClusterTree_(m, "ClusterTree");
  ClusterTree_.def(py::init<>());
  ClusterTree_.def(py::init<const Hain::Matrix &, Hain::Index>());
  ClusterTree_.def("indices", &indices,
                   "indices of the points in cluster order");
  ClusterTree_.def("levels", &levels,
                   "level of each cluster in the order of the tree iterator");
  ClusterTree_.def(
      "bb", [](const Hain::ClusterTree &tree) { return tree.bb(); },
      "bounding box of the root cluster, the columns are the lower corner, "
      "the upper corner and the side lengths");
  ClusterTree_.def(
      "toClusterOrder",
      [](const Hain::ClusterTree &tree, const Hain::Matrix &mat) {
        return tree.toClusterOrder(mat);
      },
      py::arg().noconvert(), "permutes the rows of a matrix to cluster order");
  ClusterTree_.def(
      "toNaturalOrder",
      [](const Hain::ClusterTree &tree, const Hain::Matrix &mat) {
        return tree.toNaturalOrder(mat);
      },
      py::arg().noconvert(), "permutes the rows of a matrix to natural order");
}
