#include <lsr/core/scene.h>

NAMESPACE_BEGIN

Scene::Scene(Props props) {
  
  if (props.empty())
    return;
  
  log_info << "Loading scene ...";
  /* Load shapes */
  for (auto shape_props: props.children("shape")) {
    
    // A shape module may contain multiple primitives, loaded as an proxy array
    auto shapes = (std::vector<Shape*>*)MODULE(shape_props);

    // 1. The shape array is appended
    // 2. Ownership of shape instances is transfered to Scene class
    m_shapes.insert(m_shapes.end(), shapes->begin(), shapes->end());
    
    // Delete proxy array (not instances)
    delete shapes;
  }
  log_info << "Scene loaded with " << m_shapes.size() << " primitives.";

  /* Obtain emitter list and compute emitter sampling distribution */
  std::vector<Float> weights;

  // Handle emitters in shapes
  // Specialized code for course project where multiple emitters 
  // are associated with different meshes within an obj shape.
  for (auto shape: m_shapes) {
    auto emitter = shape->m_emitter;
    // Add to emitter list if an emitter is attached to a shape
    if (emitter != nullptr) {
      emitter->m_id = weights.size();
      emitters.push_back(emitter);
      weights.push_back(1);
      // weights.push_back(emitter->power().luma());
    }
  }

  // Add emitters
  for (auto emitter_props: props.children("emitter")) {

    auto emitter = (Emitter*)MODULE(emitter_props);
    emitter->m_id = weights.size();
    emitters.push_back(emitter);
    weights.push_back(1);

    // Handle shape in emitters
    if (emitter->shape != nullptr)
      m_shapes.push_back(emitter->shape);
  }
  m_emitter_distribution = new Discrete(weights);

  /* Build accerlerator */
  log_info << "Building acceleration structure (BVH) ...";
  m_accelerator = new BVH(m_shapes);
  // TODO Record time
  // log_info << "Acceleration structure built in xx ms.";
}

Scene::~Scene() {
  for (auto shape: m_shapes) {
    delete shape;
  }
  delete m_accelerator;
  delete m_emitter_distribution;
}

bool Scene::test_intersection(const Ray &ray) const {
  
  // Use acceleration structure for fast intersection test
  return m_accelerator->test_intersection(ray);

  // Fallback routine: 
  // Intersection test by looping shapes
  for (auto shape: m_shapes) {
    if (shape->test_intersection(ray) < INF)
      return true;
  }
  return false;

}

IntersectionPtr Scene::compute_intersection(const Ray &ray) const {
  
  // Use acceleration structure for fast intersection search and computation
  return m_accelerator->compute_intersection(ray);

  // Fallback routine: 
  // Intersection computation by looping shapes
  Shape *its_shape = nullptr;
  Float t_min = INF;
  
  for (auto shape: m_shapes) {
    Float t = shape->test_intersection(ray);
    if (t < t_min) {
      t_min = t;
      its_shape = shape;
    }
  }

  if (t_min == INF || its_shape == nullptr)
    return nullptr;
  
  return its_shape->compute_intersection(ray.pos + ray.dir * t_min);
}

EmitterSamplePtr Scene::sample_emitter(const Intersection &its, Sampler *sampler) const {

  // Select one emitter from scene power distribution
  auto [id, pdf] = m_emitter_distribution->sample(sampler->get_1d());

  // Sample the selected emitter
  auto emitter_sample = emitters[id]->sample(its.pos, sampler->get_2d());

  // Early stop if sample is invalid.
  if (emitter_sample == nullptr)
    return nullptr;
  
  // Test visibility
  Ray ray(its.pos, -emitter_sample->dir, emitter_sample->dist - ITS_DELTA);
  if (test_intersection(ray))
    return nullptr;

  emitter_sample->pdf *= pdf;
  return emitter_sample;
}

EmitterEvalPtr Scene::eval_emitter(const Point3f &p, const Intersection &its) const {

  auto emitter_eval = its.emitter->eval(p, its);

  if (emitter_eval == nullptr)
    return nullptr;
  
  Float pdf = m_emitter_distribution->eval(its.emitter->m_id);
  emitter_eval->pdf *= pdf;

  return emitter_eval;
}

NAMESPACE_END