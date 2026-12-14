#ifndef RENFERERFACTORY_H
#define RENFERERFACTORY_H
#include "file_renderer.hpp"
#include "renderer_interface.hpp"
#include "standard_renderer.hpp"


class RendererFactory {
   public:
  RendererInterface* CreateRenderer(bool use_file) {
    if (use_file) {
      return new FileRenderer("render_config.json");
    }
    return new StandardRenderer();
  }
};
#endif