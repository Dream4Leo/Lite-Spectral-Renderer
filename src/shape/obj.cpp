#define TINYOBJLOADER_IMPLEMENTATION
#include <tinyobj/tiny_obj_loader.h>

#include <lsr/api/shape.h>

NAMESPACE_BEGIN

// Create shared_ptr<Mesh> for index array
// struct Mesh {
  
//   typedef std::vector<Float> Floats;
  
//   Floats m_pos, m_normal, m_tex_uv;

//   Mesh(const Floats &pos, const Floats &normal, const Floats &tex_uv)
//     : m_pos(pos), m_normal(normal), m_tex_uv(tex_uv) {}
// };

/**
 * \brief Stores a triangle within a mesh.
 * FUTURE Use Mesh and index array to save storage.
 */ 
class MeshTri: public Shape {
protected:

  Point3f p[3];
  Point2f uv[3];
  Vector3f normal;          // Face normal = dp1.cross(dp2)
  
  // Precomputed values
  Vector3f dp1, dp2;        // p1-p0 and p2-p0
  Vector2f duv1, duv2;      // uv1-uv0 and uv2-uv0
  Float dot11, dot12, dot22;// |dp1|^2, dp1.dot(dp2) and |dp2|^2 

  Float surface_area, inv_surface_area;

public:

  MeshTri(const tinyobj::index_t *indices, const tinyobj::attrib_t &attrib, 
    std::shared_ptr<BSDF> bsdf, Emitter *emitter): Shape(bsdf, emitter),
    p{
      attrib.vertices.data() + indices[0].vertex_index * 3,
      attrib.vertices.data() + indices[1].vertex_index * 3,
      attrib.vertices.data() + indices[2].vertex_index * 3
    }, 
    uv{
      attrib.texcoords.data() + indices[0].texcoord_index * 2,
      attrib.texcoords.data() + indices[1].texcoord_index * 2,
      attrib.texcoords.data() + indices[2].texcoord_index * 2
    }, 
    dp1(p[1] - p[0]), dp2(p[2] - p[0]), 
    duv1(uv[1] -uv[0]), duv2(uv[2] -uv[0]), 
    dot11(dp1.dot(dp1)), dot12(dp1.dot(dp2)), dot22(dp2.dot(dp2)), 
    surface_area(0.5 * dp1.cross(dp2).len()), 
    inv_surface_area(1.0 / surface_area) {
    
    m_bound.add(p[0]), m_bound.add(p[1]), m_bound.add(p[2]);
    
    Vector3f n0(attrib.normals.data() + indices[0].normal_index * 3);
    normal = surface_area == 0.0 ? n0 : dp1.cross(dp2).normalize();

    if (normal.dot(n0) <= 0.0) {
      normal = -normal;
      // s << "Normal direction does not agree with vertex order (CCW). "
      //   << "The computed normal is flipped to match normal data.\n";
    }
  }

  /**
   * \brief Möller-Trumbore ray-triangle intersection algorithm.
   * Returns distance t by solving (t,x,y) from equation: 
   * ray.pos + ray.dir * t = p0 * (1 - x - y) + p1 * x + p2 * y
   */
  Float test_intersection(const Ray &ray) const {
    
    Vector3f vp = ray.dir.cross(dp2);
    Float det = dp1.dot(vp);
    
    // Ray parallel to surface, exit
    if (det == 0.0)
      return INF;
    Float inv_det = 1.0 / det;

    // Compute barycentric v for p[1] and test bound
    Vector3f vr = ray.pos - p[0];
    Float bary_v = vr.dot(vp) * inv_det;

    // Early stop if barycentric v indicates an outside intersection
    if (bary_v < 0.0 || bary_v > 1.0)
      return INF;
    
    // Compute barycentric w for p[2] and test bound
    Vector3f vt = vr.cross(dp1);
    Float bary_w = ray.dir.dot(vt) * inv_det;

    // Compute distance t if intersection is in triangle
    if (bary_w >= 0.0 && bary_v + bary_w <= 1.0) {
      Float t = dp2.dot(vt) * inv_det;
      return t < ray.t_max && t > ray.t_min ? t : INF;
    }

    return INF;
  }

  IntersectionPtr compute_intersection(const Point3f &pos) const {

    // Compute barycentric coordinate
    Scalar2f bary = compute_barycentric(pos);

    // Interpolate normal, uv
    return std::make_unique<Intersection>(
      this, 
      m_emitter, 
      bsdf.get(), 
      pos, 
      normal, 
      uv[0] + duv1 * bary.x + duv2 * bary.y
    );
  }

  ShapeSample sample(const Scalar2f &u) const {
    
    // Compute barycentric coordinate
    Scalar2f bary = compute_barycentric(u);
    
    return ShapeSample(
      p[0] + dp1 * bary.x + dp2 * bary.y, 
      normal, 
      uv[0] + duv1 * bary.x + duv2 * bary.y, 
      inv_surface_area
    );
  }

  Float eval(const Intersection &its) const {
    return inv_surface_area;
  }

  Float area() const {
    return surface_area;
  }

protected:

  /**
   * \brief Compute barycentric coordinate from given position on the triangle. 
   * Code adapted from Christer Ericson's.
   */ 
  Scalar2f compute_barycentric(const Point3f &pos) const {
    Vector3f vp = pos - p[0];
    Float dotp1 = vp.dot(dp1), dotp2 = vp.dot(dp2);
    Float inv_denom = 1.0 / (dot11 * dot22 - dot12 * dot12);
    return Scalar2f(
      (dot22 * dotp1 - dot12 * dotp2) * inv_denom, 
      (dot11 * dotp2 - dot12 * dotp1) * inv_denom
    );
  }

  Scalar2f compute_barycentric(const Scalar2f &u) const {
    Float v = sqrt(u.x);
    return Scalar2f(1 - v, v * u.y);
  }

};

/**
 * \brief Construct from obj a std::vector of mesh triangles.
 */
void *obj(Props obj_props) {

  std::string filepath = obj_props.attribute("filepath").value();
  if (filepath.empty())
    log_error << "Module shape(obj) does not have a filepath specification.";

  filepath = FILE_RESOLVE(filepath);
  tinyobj::ObjReader obj_reader;

  if (!obj_reader.ParseFromFile(filepath))
    log_error << "TinyObj: " << obj_reader.Error();
  
  if (!obj_reader.Warning().empty())
    log_warn << "TinyObj: " << obj_reader.Warning();

  auto &obj_attrib = obj_reader.GetAttrib();
  auto &obj_shapes = obj_reader.GetShapes();
  auto &obj_materials = obj_reader.GetMaterials();

  // TODO Add support for xml bsdf override

  std::vector< std::shared_ptr<BSDF> > bsdfs;
  /**
   * \brief Load bsdfs.
   * This fraction of code is specialized for a course project, where 
   * the materials of the given obj is limited to Phong and 'glass'.
   * Some conventions are observed and used to convert the material 
   * description to an appropriate bsdf module of this rendering system.
   * Nevertheless, it is recommended that bsdf should be explicitly 
   * defined within the xml file, rather than burying them inside the 
   * obj-associated mtl files.
   */
  for (auto material: obj_materials) {

    auto bsdf_props = obj_props.append_child("bsdf");
    SET_ATTR(bsdf_props, "name", material.name.c_str());

    // Phong model
    if (material.name != "Glass") {
      SET_ATTR(bsdf_props, "type", "phong");
      
      auto kd = bsdf_props.append_child("diffuse_reflectance");
      SET_RGB_OR_TEXTURE(kd, material.diffuse, material.diffuse_texname);

      auto ks = bsdf_props.append_child("specular_reflectance");
      SET_RGB_OR_TEXTURE(ks, material.specular, material.specular_texname);
      
      auto ns = bsdf_props.append_child("exponent");
      SET_FLOAT_OR_TEXTURE(ns, material.shininess, material.specular_highlight_texname);
    }
    // Dielectric (Glass) model
    else {
      SET_ATTR(bsdf_props, "type", "dielectric");

      auto ks = bsdf_props.append_child("specular_reflectance");
      // Specular reflectance is mistakenly placed at 'kd'
      SET_RGB_OR_TEXTURE(ks, material.diffuse, material.reflection_texname);

      auto tr = bsdf_props.append_child("specular_transmittance");
      // MTL files lack support for transmittance texture
      SET_RGB(tr, material.transmittance);
      
      SET_ATTR(bsdf_props, "eta", material.ior);
    }

    bsdfs.push_back( std::shared_ptr<BSDF>( (BSDF*)MODULE(bsdf_props) ) );
  }

  std::map<std::string, Emitter*> emitters;
  /* Load emitters */
  for (auto emitter_props: obj_props.children("light")) {
    SET_ATTR(emitter_props, "type", "area");
    auto emitter_name = emitter_props.attribute("mtlname").value();
    emitters[emitter_name] = (Emitter*)MODULE(emitter_props);
  }

  auto mesh_tris = new std::vector<Shape*>();
  /* Load geometries */
  for (auto &obj_shape: obj_shapes) {

    auto &obj_mesh = obj_shape.mesh;
    auto tri_indices = obj_mesh.indices.data();

    for (auto material_id: obj_mesh.material_ids) {

      // Find associated bsdf
      auto bsdf = bsdfs[material_id];

      // Find associated emitter and create a copy
      auto emitter_name = obj_materials[material_id].name;
      Emitter *emitter = nullptr;

      auto iter = emitters.find(emitter_name);
      if (iter != emitters.end())
        emitter = iter->second->copy();
      
      // Create a triangle instance from mesh data and indices
      auto tri = new MeshTri(tri_indices, obj_attrib, bsdf, emitter);

      // Associate the copied emitter to triangle
      if (emitter != nullptr)
        emitter->shape = tri;

      mesh_tris->push_back(tri);

      tri_indices += 3;
    }
    
  }

  for (auto emitter: emitters)
    delete emitter.second;

  return mesh_tris;
}

EXPORT_V(obj);
NAMESPACE_END