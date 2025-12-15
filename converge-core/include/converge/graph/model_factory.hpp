#pragma once

#if CONVERGE_USE_MODULES
import converge.graph.model_factory;
#else

#include "converge/graph/imodel.hpp"

#include <memory>

namespace converge::graph {

// Creates a minimal stub router model. Intended for scaffolding and demos.
// Production will provide an ONNX-backed model implementation.
std::shared_ptr<IModel> make_stub_router_model();

} // namespace converge::graph

#endif
