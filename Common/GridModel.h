/**
 * @file GridModel.h
 * @brief Data model for the 20 x 20 grid of selectable points.
 */
#ifndef ARTICULUS_COMMON_GRID_MODEL_H
#define ARTICULUS_COMMON_GRID_MODEL_H

#include "CoordinateMapper.h"
#include "GeometryUtils.h"

#include <vector>

namespace articulus {

/**
 * @brief Represents one discrete point on the 20 x 20 grid.
 */
struct GridPoint {
    int row;
    int col;
    double x;
    double y;
    bool selected;

    GridPoint() : row(0), col(0), x(0.0), y(0.0), selected(false) {}
};

/**
 * @brief Single source of truth for the 400 grid points and their selection states.
 */
class GridModel {
public:
    explicit GridModel(const CoordinateMapper& mapper);

    /**
     * @brief Updates all 400 point coordinates using the mapper while preserving selection flags.
     */
    void rebuildLayout(const CoordinateMapper& mapper);

    /**
     * @brief Resets all 400 points to unselected (gray).
     */
    void clearSelection();

    /**
     * @brief Finds the index of the nearest grid point within maxDistance.
     *
     * @param x Mouse/canvas X coordinate.
     * @param y Mouse/canvas Y coordinate.
     * @param maxDistance Maximum allowed distance to consider a hit.
     * @return Index in [0, 399], or -1 if no point is within maxDistance.
     */
    int findNearestPoint(double x, double y, double maxDistance) const;

    /**
     * @brief Toggles the selection state of a grid point by index.
     * @return true if index was valid and toggled.
     */
    bool toggleSelection(int index);

    /**
     * @brief Explicitly sets selection state for a grid point by index.
     */
    void setSelected(int index, bool selected);

    /**
     * @brief Applies a list of selected indices after clearing previous selection.
     */
    void setSelectedIndices(const std::vector<int>& indices);

    /**
     * @brief Returns canvas coordinates of all currently selected points.
     */
    std::vector<Point2D> getSelectedCoordinates() const;

    /**
     * @brief Returns count of currently selected points.
     */
    std::size_t getSelectedCount() const;

    const std::vector<GridPoint>& getPoints() const { return points_; }

private:
    std::vector<GridPoint> points_;
};

} // namespace articulus

#endif // ARTICULUS_COMMON_GRID_MODEL_H
