#pragma once

#include <lsr/core/common.h>
#include <lsr/api/shape.h>

NAMESPACE_BEGIN

struct BVHNode {

  Bound3f m_bound;
  BVHNode *m_subnodes[2];
  int m_l, m_r;

  BVHNode(int l, int r): m_l(l), m_r(r) {
    m_subnodes[0] = m_subnodes[1] = nullptr;
  }

  ~BVHNode() {
    if (m_subnodes[0] != nullptr)
      delete m_subnodes[0];
    if (m_subnodes[1] != nullptr)
      delete m_subnodes[1];
  }
};

class BVH {
protected:

  // Root node of BVH tree
  BVHNode *m_root;

  // Proxy array (without ownership)
  std::vector<Shape*> shapes;

public:

  BVH(const std::vector<Shape*> &shapes): shapes(shapes) {
    m_root = build(0, shapes.size());
  }  
  
  bool test_intersection(const Ray &ray) const {
    return test_intersection(m_root, ray);
  }
  
  IntersectionPtr compute_intersection(const Ray &_ray) const;

  ~BVH() {
    delete m_root;
  }

protected:

  bool test_intersection(BVHNode *node, const Ray &ray) const;
  
  Shape* find_intersection(BVHNode *node, Ray &ray) const;

  BVHNode* build(int l, int r);
};

NAMESPACE_END