#include <lsr/api/integrator.h>
#include <lsr/api/sampler.h>
#include <lsr/api/camera.h>

NAMESPACE_BEGIN

/**
 * \brief Path tracing integrator 
 */
class Path: public Integrator {
protected:

  // Minimum depth to start Russian roulette
  const int m_max_depth;
  const int m_rr_depth;

public:

  Path(Props props): Integrator(props),
    m_max_depth(props.attribute("max_depth").as_int(-1)), 
    m_rr_depth(props.attribute("rr_depth").as_int(3)) {}

  bool render(const Scene &scene, Camera *camera) {
    
    auto film = camera->m_film;

    // Divide image into blocks for parallel rendering
    int block_nx = ceil(Float(film->m_width) / BLOCK),
        block_ny = ceil(Float(film->m_height) / BLOCK);
    int n_blocks = block_nx * block_ny;

    PARALLEL_START(8, n_blocks)
    for (int block_id = 0; block_id < n_blocks; ++block_id) {

      Sampler *sampler = m_sampler->copy();
      
      // Compute block index
      int block_y = block_id / block_nx,
          block_x = block_id % block_nx;
      
      // Compute block bounds [xl, xr) by [yl, yr)
      int yl = block_y * BLOCK, yr = std::min(yl + BLOCK, film->m_height), 
          xl = block_x * BLOCK, xr = std::min(xl + BLOCK, film->m_width);
      
      // Serially loop pixels within block
      for (int y = yl; y < yr; ++y) {
        for (int x = xl; x < xr; ++x) {

          Point2f pixel(x, y);
          sampler->generate();

          // Generate and evaluate samples within pixel
          for (int k = 0; k < sampler->m_spp; ++k) {

            // Generate samples on film
            Point2f p_film = pixel + sampler->get_2d();
            
            // Generate the associated sample ray and evaluate it
            Ray ray = camera->generate_ray(p_film);
            Spectrum L = Li(ray, scene, sampler);
            
            // Record the sampled value on film
            film->add_sample(p_film, L);
            sampler->next();
          }
        }
      }

      delete sampler;
      PARALLEL_UPDATE(block_id)
    }
    
    PARALLEL_STOP
    return true;
  }

  Spectrum Li(Ray ray, const Scene &scene, Sampler *sampler) const {

    Spectrum L(0.), throughput(1.);
    bool from_delta_bsdf = false;

    int depth = 1;
    for (auto its = scene.compute_intersection(ray); 
      m_max_depth == -1 || depth < m_max_depth; ++depth) {
      
      if (depth == 1 && its == nullptr)
        // FUTURE add environment emission
        break;

      // Add emission if camera ray directly hits emitter 
      if (depth == 1 && its->is_emitter()) {
        auto emitter_eval = scene.eval_emitter(ray.pos, *its);
        if (emitter_eval != nullptr)
          L += throughput * emitter_eval->val;
      }

      from_delta_bsdf = its->bsdf->is_delta();

      if (!from_delta_bsdf) {
        
        /* --- MIS: sample emitter --- */
        auto emitter_sample = scene.sample_emitter(*its, sampler);
        
        // If emitter sample is valid (sample not occluded)
        if (emitter_sample != nullptr) {
          
          // Evaluate bsdf with sampled emitter diection
          auto bsdf_eval = its->eval_bsdf(-emitter_sample->dir, -ray.dir);

          // No contribution to estimator if bsdf is a delta or zero-valued
          if (bsdf_eval != nullptr)
            L += throughput * bsdf_eval->val 
              * emitter_sample->val / emitter_sample->pdf 
              * mis_weight(emitter_sample->pdf, bsdf_eval->pdf);
        }
      }


      /* --- MIS: sample BSDF --- */
      auto bsdf_sample = its->sample_bsdf(sampler->get_2d(), -ray.dir);
      
      // bsdf is zero-valued, stop tracing
      if (bsdf_sample == nullptr)
        break;

      throughput *= bsdf_sample->val / bsdf_sample->pdf;

      /* Trace next ray in sampled bsdf direction */
      ray = Ray(its->pos, bsdf_sample->dir);
      its = scene.compute_intersection(ray);

      // Stop proceeding if ray exits scene
      if (its == nullptr)
        // FUTURE add environment emission
        break;

      /** *** IMPORTANT ***
       * If an emitter is hitted, evaluate its contribution HERE 
       * to ensure that MIS of current depth is correct.
       * Evaluation cannot be postponed because the upcoming
       * Russian roulette weights throughput for the next depth.
       */
      if (its->is_emitter()) {
        auto emitter_eval = scene.eval_emitter(ray.pos, *its);
        // Emitter is delta
        if (emitter_eval != nullptr)
          // Throughput has been multiplied by bsdf
          L += throughput * emitter_eval->val * (from_delta_bsdf ? 1 : 
            mis_weight(bsdf_sample->pdf, emitter_eval->pdf));
      }

      /* Perform Russian roulette for path termination */
      if (depth >= m_rr_depth) {
        Float q = std::min((Float)0.95, throughput.max());
        if (sampler->get_1d() >= q)
          break;
        throughput /= q;
      }
    }
    // FUTURE Record sample statistics
    return L;
  }

  /* Multiple importance sampling using power heuristic */
  Float mis_weight(Float pdf0, Float pdf1) const {
    return pdf0 * pdf0 / (pdf0 * pdf0 + pdf1 * pdf1);
  }

};

EXPORT(Path);
NAMESPACE_END