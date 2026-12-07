#include "prx/libSceFreeType/include/Api.hpp"
#include "prx/libSceFreeType/include/GuestObjects.hpp"
#include "prx/libSceFreeType/include/SmallBuffer.hpp"
#include "prx/libc/include/general/VabiMacros.hpp"

#include FT_OUTLINE_H

#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>

using namespace FreeType;

namespace {

FT_Pos HostCoordinate(std::int64_t value, const char* function) {
    if (value < std::numeric_limits<FT_Pos>::min() || value > std::numeric_limits<FT_Pos>::max()) {
        throw std::runtime_error(std::string(function) + ": a value outside the host FT_Pos range is not implemented");
    }
    return static_cast<FT_Pos>(value);
}

struct NativeOutline {
    SmallBuffer<FT_Vector, 128> points;
    FT_Outline outline{};

    NativeOutline(const GuestOutline& guest, const char* function) {
        points.ResizeUninitialized(guest.n_points);
        for (std::size_t index = 0; index < guest.n_points; ++index) {
            points[index] = {HostCoordinate(guest.points[index].x, function), HostCoordinate(guest.points[index].y, function)};
        }
        outline = {guest.n_contours, guest.n_points, points.Data(), guest.tags, guest.contours, guest.flags};
    }

    void Publish(GuestOutline& guest) const {
        for (std::size_t index = 0; index < points.Size(); ++index) guest.points[index] = {points[index].x, points[index].y};
    }
};

}

extern "C" {

int APS5_VABI FT_Outline_Embolden_nid_postfix(GuestOutline* outline, std::int64_t strength) {
    if (!outline) return FT_Outline_Embolden(nullptr, 0);
    if (strength / 2 == 0) return FT_Err_Ok;
    NativeOutline native(*outline, __func__);
    const FT_Error error = FT_Outline_Embolden(&native.outline, HostCoordinate(strength, __func__));
    native.Publish(*outline);
    return error;
}

int APS5_VABI FT_Outline_EmboldenXY_nid_postfix(GuestOutline* outline, std::int64_t xStrength, std::int64_t yStrength) {
    if (!outline) return FT_Outline_EmboldenXY(nullptr, 0, 0);
    if (xStrength / 2 == 0 && yStrength / 2 == 0) return FT_Err_Ok;
    NativeOutline native(*outline, __func__);
    const FT_Error error = FT_Outline_EmboldenXY(&native.outline, HostCoordinate(xStrength, __func__), HostCoordinate(yStrength, __func__));
    native.Publish(*outline);
    return error;
}

void APS5_VABI FT_Outline_Transform_nid_postfix(const GuestOutline* outline, const GuestMatrix* matrix) {
    if (!outline || !matrix || !outline->points) return;
    if constexpr (sizeof(FT_Pos) < sizeof(std::int64_t)) {
        for (std::size_t index = 0; index < outline->n_points; ++index) {
            HostCoordinate(outline->points[index].x, __func__);
            HostCoordinate(outline->points[index].y, __func__);
        }
        const FT_Matrix host{HostCoordinate(matrix->xx, __func__), HostCoordinate(matrix->xy, __func__), HostCoordinate(matrix->yx, __func__),
                             HostCoordinate(matrix->yy, __func__)};
        const GuestMatrix transform{host.xx, host.xy, host.yx, host.yy};
        auto* writablePoints = const_cast<GuestVector*>(outline->points);
        for (std::size_t index = 0; index < outline->n_points; ++index) {
            FT_Vector_Transform_nid_postfix(&writablePoints[index], &transform);
        }
        return;
    }
    NativeOutline native(*outline, __func__);
    const FT_Matrix host{HostCoordinate(matrix->xx, __func__), HostCoordinate(matrix->xy, __func__), HostCoordinate(matrix->yx, __func__),
                         HostCoordinate(matrix->yy, __func__)};
    FT_Outline_Transform(&native.outline, &host);
    native.Publish(*const_cast<GuestOutline*>(outline));
}

}
