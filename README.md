# 2D Transformations in Computer Graphics

## Overview

This repository contains a comprehensive, production-ready C implementation of 2D geometric transformations for polygonal objects in computer graphics. The program demonstrates fundamental transformation operations including translation, scaling, rotation, reflection, and shearing.

## Features

- **Support for Arbitrary Polygons**: Works with any polygon (triangle, square, pentagon, etc.)
- **Comprehensive Error Handling**: Robust validation and error reporting
- **Dynamic Memory Management**: Safe allocation and deallocation of polygon vertices
- **Mathematical Precision**: Epsilon-based floating-point comparisons
- **Interactive Interface**: User-friendly menu-driven interface
- **Matrix Operations**: Complete 3x3 homogeneous transformation matrices
- **Composite Transformations**: Support for chained transformations
- **Academic Focus**: Extensive documentation and mathematical foundations

## Mathematical Foundation

### Homogeneous Coordinates

The program uses homogeneous coordinates to represent 2D points as 3D vectors (x, y, 1), enabling all affine transformations to be expressed as matrix multiplications. This unified approach was pioneered by Ivan Sutherland in his seminal 1963 Sketchpad system.

For a point P = [x, y, 1]ᵀ and transformation matrix T, the transformed point P' is:
```
P' = T × P
```

### Transformation Matrices

All transformations use 3×3 matrices in the following general form:
```
[x']   [a b tx] [x]
[y'] = [c d ty] [y]
[1 ]   [0 0  1] [1]
```

## Supported Transformations

### 1. Translation

Moves objects by adding offset vectors to each vertex.

**Matrix Form:**
```
[1  0  tx]
[0  1  ty]
[0  0   1]
```

**Formula:** (x', y') = (x + tx, y + ty)

**Visual Example:**

[21]

### 2. Scaling

Resizes objects relative to a fixed point (typically the centroid).

**Matrix Form:**
```
[sx  0  0]
[0  sy  0]
[0   0  1]
```

**Formula:** (x', y') = fixed + (sx × (x - fixed.x), sy × (y - fixed.y))

**Visual Example:**

[23]

### 3. Rotation

Rotates objects around a pivot point by a specified angle.

**Matrix Form:**
```
[cos(θ) -sin(θ)  0]
[sin(θ)  cos(θ)  0]
[  0       0     1]
```

**Formula:** 
- x' = (x - px) × cos(θ) - (y - py) × sin(θ) + px
- y' = (x - px) × sin(θ) + (y - py) × cos(θ) + py

**Visual Example:**

[22]

### 4. Reflection

Creates mirror images across specified lines.

**Matrix Form (for line y = mx + c):**
```
[cos(2α)  sin(2α)  0]
[sin(2α) -cos(2α)  0]
[   0        0     1]
```
where α = atan(m)

**Visual Example:**

[24]

### 5. Shearing

Distorts objects by shifting coordinates proportionally.

**Matrix Form:**
```
[1   shx  0]
[shy  1   0]
[0    0   1]
```

**Formula:**
- x' = x + shx × y
- y' = shy × x + y

## Code Structure

### Core Data Structures

```c
// Point structure
typedef struct {
    double x, y;
} Point;

// Polygon structure with metadata
typedef struct {
    int numVertices;
    Point *vertices;
    Point centroid;
    double area;
    int isValid;
} Polygon;

// 3x3 transformation matrix
typedef struct {
    double m[3][3];
} Matrix3x3;
```

### Error Handling

The program implements comprehensive error handling with enumerated error codes:

```c
typedef enum {
    TRANSFORM_SUCCESS = 0,
    TRANSFORM_MEMORY_ERROR,
    TRANSFORM_INVALID_INPUT,
    TRANSFORM_MATH_ERROR,
    TRANSFORM_BOUNDS_ERROR
} TransformResult;
```

### Key Functions

- `createPolygon()`: Dynamic polygon creation with validation
- `translate()`, `scale()`, `rotate()`, `reflect()`, `shear()`: Transformation functions
- `copyPolygon()`: Safe polygon duplication
- `calculatePolygonProperties()`: Compute centroid and area
- `validatePolygon()`: Check for degenerate cases

## Compilation and Usage

### Prerequisites

- C compiler (GCC recommended)
- Math library support (`-lm` flag)
- Standard C library

### Compilation

```bash
# Standard compilation
gcc -std=c99 -Wall -Wextra -O2 -o transforms robust_2d_transforms.c -lm

# Debug mode
gcc -std=c99 -Wall -Wextra -g -DDEBUG -o transforms_debug robust_2d_transforms.c -lm

# With additional warnings
gcc -std=c99 -Wall -Wextra -Wpedantic -Werror -O2 -o transforms robust_2d_transforms.c -lm
```

### Running the Program

```bash
./transforms
```

### Example Usage Session

```
=== ROBUST 2D TRANSFORMATIONS PROGRAM ===
Enhanced for Academic Excellence and Production Use
Supports arbitrary polygons with comprehensive error handling

Enter number of vertices (3-1000): 3
Enter coordinates for 3 vertices (x y pairs):
Vertex 1 (x y): 0 0
Vertex 2 (x y): 2 0
Vertex 3 (x y): 1 2

Original Polygon:
Vertices: 3, Area: 2.000
Centroid: (1.000, 0.667)
V1: (0.000, 0.000)
V2: (2.000, 0.000)
V3: (1.000, 2.000)

=== TRANSFORMATION MENU ===
1. Translate
2. Scale (about centroid)
3. Rotate (about centroid)
4. Reflect (about line y=mx+c)
5. Shear
6. Composite (Rotate then Scale)
0. Exit
Choice: 1
Enter tx: 3
Enter ty: 2

Translation Matrix:
[    1.000     0.000     3.000 ]
[    0.000     1.000     2.000 ]
[    0.000     0.000     1.000 ]

After Translation:
Vertices: 3, Area: 2.000
Centroid: (4.000, 2.667)
V1: (3.000, 2.000)
V2: (5.000, 2.000)
V3: (4.000, 4.000)
```

### Translation Example
Original triangle at (1,1), (4,1), (2.5,4) translated by vector (3,2):
- The shape maintains its size and orientation
- All vertices shift by the same displacement vector
- Centroid moves by the translation vector

### Rotation Example
Square rotated 45° about its center:
- Shape and size preserved
- All vertices rotate around the pivot point
- Distance relationships maintained

### Scaling Example
Rectangle scaled by factors (1.5, 2.0) about its center:
- Width increases by 50%, height doubles
- Centroid remains fixed
- Aspect ratio changes due to non-uniform scaling

### Reflection Example
Triangle reflected across the y-axis:
- Creates mirror image
- X-coordinates negated, Y-coordinates unchanged
- Orientation reversed (chirality change)

## Advanced Features

### Composite Transformations

The program supports chaining transformations through matrix multiplication:

```c
// Example: Rotate 45° then scale by 2x
Matrix3x3 rotation = createRotationMatrix(PI/4);
Matrix3x3 scaling = createScalingMatrix(2.0, 2.0);
Matrix3x3 composite = multiplyMatrices(&scaling, &rotation);
```

**Note**: Matrix multiplication is non-commutative, so order matters!

### Polygon Properties Calculation

The program automatically computes:
- **Centroid**: Average of all vertex coordinates
- **Area**: Using the shoelace formula
- **Validity**: Checks for degenerate cases

```c
// Shoelace formula for polygon area
double area = 0.0;
for (int i = 0; i < n; i++) {
    int j = (i + 1) % n;
    area += vertices[i].x * vertices[j].y;
    area -= vertices[j].x * vertices[i].y;
}
area = fabs(area) / 2.0;
```

## Error Handling and Validation

### Input Validation
- Coordinate bounds checking
- Valid vertex count (3 ≤ n ≤ 1000)
- Mathematical constraint validation (non-zero scaling factors)

### Memory Management
- Safe allocation with error checking
- Automatic cleanup on failure
- Prevention of memory leaks

### Mathematical Edge Cases
- Handling of degenerate polygons
- Division by zero prevention
- Floating-point precision considerations

## Performance Considerations

### Time Complexity
- **Single Transformation**: O(n) where n is the number of vertices
- **Matrix Multiplication**: O(1) for 3×3 matrices
- **Polygon Validation**: O(n) for collinearity checking

### Space Complexity
- **Memory Usage**: O(n) for vertex storage
- **Dynamic Allocation**: Scales with polygon size
- **Matrix Storage**: Fixed O(1) overhead

## Theoretical Background

### Affine Transformations
All implemented transformations are affine transformations, which:
- Preserve parallelism of lines
- Preserve ratios of distances along lines
- Map straight lines to straight lines
- Have well-defined inverse transformations

### Homogeneous Coordinate Benefits
1. **Unified Representation**: All transformations as matrix multiplication
2. **Translation Support**: Enables translation as linear transformation
3. **Perspective Preparation**: Foundation for 3D projective geometry
4. **Computational Efficiency**: Single matrix operation for complex transformations






