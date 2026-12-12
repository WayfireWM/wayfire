#include "xwayland-surface.hpp"
#include <cmath>

void wf::xw::xwayland_surface_node_t::set_scale(float scale)
{
    if ((scale > 0.0f) && (scale != this->current_scale))
    {
        wf::scene::damage_node(this, this->get_bounding_box());
        const double rescale = static_cast<double>(this->current_scale) / scale;

        this->size_on_primary_output.width  *= rescale;
        this->size_on_primary_output.height *= rescale;
        if ((this->size_on_primary_output.width > 0.0) || (this->size_on_primary_output.height > 0.0))
        {
            this->current_state.size.width  = int(std::lround(this->size_on_primary_output.width));
            this->current_state.size.height = int(std::lround(this->size_on_primary_output.height));
        } else
        {
            this->current_state.size.width  = int(std::lround(this->current_state.size.width * rescale));
            this->current_state.size.height = int(std::lround(this->current_state.size.height * rescale));
        }

        this->current_state.accumulated_damage *= rescale;
        this->current_state.opaque_region *= rescale;
        if (this->current_state.src_viewport.has_value())
        {
            wlr_fbox& box = this->current_state.src_viewport.value();
            box.x     *= rescale;
            box.y     *= rescale;
            box.width *= rescale;
            box.height *= rescale;
        }

        this->current_scale = scale;
        if (this->guess_primary_output())
        {
            this->size_on_primary_output = calculate_primary_output_size(this->current_state);
        }

        this->current_state.opaque_region &= get_render_geometry();
        wf::scene::damage_node(this, this->get_bounding_box());
    }
}

std::string wf::xw::xwayland_surface_node_t::stringify() const
{
    std::ostringstream name;
    name << "xwayland(scale=" << current_scale << ") " << wlr_surface_node_t::stringify();
    return name.str();
}

wf::pointf_t wf::xw::xwayland_surface_node_t::to_local(const wf::pointf_t& point)
{
    return {point.x * current_scale, point.y * current_scale};
}

wf::pointf_t wf::xw::xwayland_surface_node_t::to_global(const wf::pointf_t& point)
{
    return {point.x / current_scale, point.y / current_scale};
}

void wf::xw::xwayland_surface_node_t::apply_state(scene::surface_state_t&& state)
{
    const wf::dimensionsf_t exact_scaled_size{
        state.size.width / static_cast<double>(current_scale),
        state.size.height / static_cast<double>(current_scale)
    };
    state.size = wf::dimensions_t{
        static_cast<int>(std::lround(exact_scaled_size.width)),
        static_cast<int>(std::lround(exact_scaled_size.height))
    };
    state.accumulated_damage *= (1.0 / current_scale);
    state.opaque_region *= (1.0 / current_scale);
    if (state.src_viewport.has_value())
    {
        wlr_fbox& box = state.src_viewport.value();
        box.x     /= current_scale;
        box.y     /= current_scale;
        box.width /= current_scale;
        box.height /= current_scale;
    }

    wlr_surface_node_t::apply_state(std::move(state));
    if (!this->guess_primary_output() && (current_scale != 1.0f))
    {
        this->size_on_primary_output = exact_scaled_size;
        this->current_state.opaque_region &= get_render_geometry();
    }
}

std::optional<wf::scene::input_node_t> wf::xw::xwayland_surface_node_t::find_node_at(const wf::pointf_t& at)
{
    auto local = to_local(at);
    return wlr_surface_node_t::find_node_at(local);
}
