#include <lsr/core/bvh.h>

NAMESPACE_BEGIN

bool BVH::test_intersection(BVHNode *node, const Ray &ray) const {
  
  if (!node->m_bound.test_intersection(ray))
    return false;

  // Is leaf node
  if (node->m_subnodes[0] == nullptr && node->m_subnodes[1] == nullptr) {
    // Test each shape
    for (int i = node->m_l; i < node->m_r; ++i) {
      if (shapes[i]->test_intersection(ray) < INF)
        return true;
    }
    return false;
  }

  // Otherwise test subnodes
  return test_intersection(node->m_subnodes[0], ray) 
      || test_intersection(node->m_subnodes[1], ray);
}

Shape* BVH::find_intersection(BVHNode *node, Ray &ray) const {

  if (!node->m_bound.test_intersection(ray))
    return nullptr;
  
  // Is leaf node
  if (node->m_subnodes[0] == nullptr && node->m_subnodes[1] == nullptr) {
    
    // Test each shape to find closest intersection
    Shape *its_shape = nullptr;
    
    for (int i = node->m_l; i < node->m_r; ++i) {
      Float t = shapes[i]->test_intersection(ray);
      if (t < INF) {
        ray.t_max = t;
        its_shape = shapes[i];
      }
    }
    return its_shape;
  }
  // Otherwise test subnodes
  // TODO Test near node first
  auto its_shape0 = find_intersection(node->m_subnodes[0], ray);
  auto its_shape1 = find_intersection(node->m_subnodes[1], ray);
  return its_shape1 ? its_shape1 : its_shape0;
}

IntersectionPtr BVH::compute_intersection(const Ray &_ray) const {
  
  Ray ray(_ray);
  auto its_shape = find_intersection(m_root, ray);
  
  if (its_shape == nullptr)
    return nullptr;
  
  return its_shape->compute_intersection(ray.pos + ray.dir * ray.t_max);
}

BVHNode* BVH::build(int l, int r) {
    
  auto node = new BVHNode(l, r);
  Bound3f center_bound;
  
  for (int i = l; i < r; ++i) {
    auto &bound = shapes[i]->m_bound;
    node->m_bound.add(bound);
    center_bound.add(bound.center());
  }

  // Return as leaf node if contains minimum shapes
  if (r - l == 2)
    return node;

  int dim = center_bound.max_dim();
  Float midpoint = center_bound.center(dim);

  // Return as leaf node if shapes center the same position
  if (center_bound.p_min[dim] == center_bound.p_max[dim])
    return node;

  int mid = std::partition(&shapes[l], &shapes[r-1]+1, 
    [dim, midpoint](const Shape *shape) {
      return shape->m_bound.center(dim) < midpoint;
    }
  ) - shapes.data();

  // Fallback to mid sep if required
  // if (mid == l || mid == r) {
  //   mid = (l + r) / 2;
  //   std::nth_element(&shapes[l], &shapes[mid], &shapes[r-1]+1, 
  //     [dim](const Shape *a, const Shape *b) {
  //       return a->bound.center(dim) < b->bound.center(dim);
  //     }
  //   );
  // }

  node->m_subnodes[0] = build(l, mid);
  node->m_subnodes[1] = build(mid, r);
  return node;
}

NAMESPACE_END