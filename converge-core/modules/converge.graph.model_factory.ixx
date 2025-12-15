module;

#include <memory>

export module converge.graph.model_factory;

import converge.graph.imodel;

export namespace converge::graph {

// Creates a minimal stub router model. Intended for scaffolding and demos.
// Production will provide an ONNX-backed model implementation.
std::shared_ptr<IModel> make_stub_router_model();

} // namespace converge::graph
