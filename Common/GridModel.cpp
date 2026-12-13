/**
 * @file GridModel.cpp
 * @brief Implementation of the 20 x 20 GridModel.
 */
#include "GridModel.h"

#include <limits>

namespace articulus {

GridModel::GridModel(const CoordinateMapper& mapper) {
    points_.resize(CoordinateMapper::kTotalPoints);
    for (int row = 0; row < CoordinateMapper::kGridRows; ++row) {
        for (int col = 0; col < CoordinateMapper::kGridCols; ++col) {
            const int idx = row * CoordinateMapper::kGridCols + col;
            points_[idx].row = row;
            points_[idx].col = col;
            points_[idx].selected = false;
        }
    }
    rebuildLayout(mapper);
}

void GridModel::rebuildLayout(const CoordinateMapper& mapper) {
    for (GridPoint& pt : points_) {
        const Point2D pos = mapper.gridToCanvas(pt.row, pt.col);
        pt.x = pos.x;
        pt.y = pos.y;
    }
}

void GridModel::clearSelection() {
    for (GridPoint& pt : points_) {
        pt.selected = false;
    }
}

int GridModel::findNearestPoint(double x, double y, double maxDistance) const {
    if (maxDistance <= 0.0) {
        return -1;
    }
    const Point2D target(x, y);
    const double maxDistSq = maxDistance * maxDistance;
    double bestDistSq = std::numeric_limits<double>::max();
    int bestIndex = -1;

    for (std::size_t i = 0; i < points_.size(); ++i) {
        const Point2D candidate(points_[i].x, points_[i].y);
        const double d2 = GeometryUtils::distanceSquared(target, candidate);
        if (d2 < bestDistSq) {
            bestDistSq = d2;
            bestIndex = static_cast<int>(i);
        }
    }

    if (bestIndex >= 0 && bestDistSq <= maxDistSq) {
        return bestIndex;
    }
    return -1;
}

bool GridModel::toggleSelection(int index) {
    if (index < 0 || static_cast<std::size_t>(index) >= points_.size()) {
        return false;
    }
    points_[index].selected = !points_[index].selected;
    return true;
}

void GridModel::setSelected(int index, bool selected) {
    if (index < 0 || static_cast<std::size_t>(index) >= points_.size()) {
        return;
    }
    points_[index].selected = selected;
}

void GridModel::setSelectedIndices(const std::vector<int>& indices) {
    clearSelection();
    for (int idx : indices) {
        setSelected(idx, true);
    }
}

std::vector<Point2D> GridModel::getSelectedCoordinates() const {
    std::vector<Point2D> result;
    for (const GridPoint& pt : points_) {
        if (pt.selected) {
            result.emplace_back(pt.x, pt.y);
        }
    }
    return result;
}

std::size_t GridModel::getSelectedCount() const {
    std::size_t count = 0;
    for (const GridPoint& pt : points_) {
        if (pt.selected) {
            ++count;
        }
    }
    return count;
}

} // namespace articulus
