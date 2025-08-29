#pragma once

#include <lsr/core/common.h>
#include <lsr/core/scene.h>
#include <lsr/api/camera.h>
#include <progress.h>

NAMESPACE_BEGIN

/**
 * \brief Abstract base class of all integrators.
 */
class Integrator {
protected:
  
  // Generates 1D/2D [0,1) samples
  Sampler *m_sampler;

public:

  /**
   * \brief Render the scene.
   */
  virtual bool render(const Scene &scene, Camera *camera) = 0;
  
  virtual ~Integrator() {
    delete m_sampler;
  }

protected:

  Integrator(Props props) {
    m_sampler = (Sampler*)MODULE(props, "sampler", "independent");
  }

};

NAMESPACE_END

#define STR(x) #x

#define PARALLEL_START(n_threads, n_blocks) \
  log_info << "Start rendering ..."; \
  ProgressBar progress; \
  progress.start(n_blocks); \
  _Pragma(STR(omp parallel for num_threads(n_threads) schedule(static) shared(progress)))

#define PARALLEL_UPDATE(block_id) \
  progress.update(block_id);

#define PARALLEL_STOP \
  progress.stop(); \
  log_info << "Rendering completed in " << progress.time_it_took() << " seconds.";
