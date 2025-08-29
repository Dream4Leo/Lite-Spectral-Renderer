#include <lsr/api/integrator.h>

using namespace lsr;

int main(int argc, char **argv) {

  if (argc == 1)
    log_error << "Expected path to scene description file as a parameter.";
  
  /* 1. Load description from XML */
  xml_path = argv[1];

  pugi::xml_document xml;

  auto parsed = xml.load_file(xml_path.c_str());
  if (!parsed)
    log_error << "Pugixml: " << std::string(parsed.description());

#ifdef SPECTRAL_RENDERING
  Spectrum::init();
#endif

  // Camera( Film( Filter ) )
  Camera *camera = (Camera*)MODULE(xml, "camera");

  // Integrator( Sampler )
  Integrator *integrator = (Integrator*)MODULE(xml, "integrator", "path");

  // Scene( [ Shape( BSDF ) ], [ Emitter ] )
  Scene scene(xml.child("scene"));


  /* 2. Render */
  integrator->render(scene, camera);

  /* 3. Save image */
  auto img_path = argc > 2 ? argv[2] : xml_path.string();
  
  if (camera->m_film->write(img_path))
    log_info << "Image saved to " << img_path << ".";
  else
    log_error << "Image not saved.";

  /* 4. Cleanup and Exit */
  delete integrator;
  delete camera;

  return 0;
}