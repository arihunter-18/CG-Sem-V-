#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <errno.h>

// Configuration constants
#define PI 3.14159265358979323846
#define EPSILON 1e-9
#define MAX_VERTICES 1000
#define MIN_VERTICES 3
#define MAX_COORDINATE 32767
#define MIN_COORDINATE -32768

// Error codes for robust error handling
typedef enum {
    TRANSFORM_SUCCESS = 0,
    TRANSFORM_MEMORY_ERROR,
    TRANSFORM_INVALID_INPUT,
    TRANSFORM_MATH_ERROR,
    TRANSFORM_BOUNDS_ERROR
} TransformResult;

// Enhanced point structure with validation
typedef struct {
    double x, y;
} Point;

// Robust polygon structure with metadata
typedef struct {
    int numVertices;
    Point *vertices;
    Point centroid;
    double area;
    int isValid;
} Polygon;

// Matrix structure for cleaner operations
typedef struct {
    double m[3][3];
} Matrix3x3;

// Function prototypes with error handling
TransformResult createPolygon(Polygon *poly, int numVertices);
void destroyPolygon(Polygon *poly);
TransformResult copyPolygon(const Polygon *src, Polygon *dest);
TransformResult validatePolygon(const Polygon *poly);
TransformResult calculatePolygonProperties(Polygon *poly);

// Enhanced transformation functions
TransformResult translate(const Polygon *src, Polygon *dest, double tx, double ty);
TransformResult scale(const Polygon *src, Polygon *dest, double sx, double sy, const Point *pivot);
TransformResult rotate(const Polygon *src, Polygon *dest, double angleRadians, const Point *pivot);
TransformResult reflect(const Polygon *src, Polygon *dest, double m, double c);
TransformResult shear(const Polygon *src, Polygon *dest, double shx, double shy);
TransformResult applyMatrix(const Polygon *src, Polygon *dest, const Matrix3x3 *matrix);

// Matrix operations
Matrix3x3 createIdentityMatrix(void);
Matrix3x3 createTranslationMatrix(double tx, double ty);
Matrix3x3 createScalingMatrix(double sx, double sy);
Matrix3x3 createRotationMatrix(double angleRadians);
Matrix3x3 createShearMatrix(double shx, double shy);
Matrix3x3 multiplyMatrices(const Matrix3x3 *a, const Matrix3x3 *b);
void printMatrix(const Matrix3x3 *matrix, const char *name);

// Utility functions
double normalizeAngle(double angleRadians);
int doubleEquals(double a, double b);
TransformResult validateInput(double value, double min, double max);
Point calculateCentroid(const Polygon *poly);
void displayPolygon(const Polygon *poly, const char *title);

// Enhanced user interface
void displayMenu(void);
TransformResult getUserInput(const char *prompt, double *value);
TransformResult runInteractiveSession(void);

int main(void) {
    printf("=== ROBUST 2D TRANSFORMATIONS PROGRAM ===\n");
    printf("Enhanced for Academic Excellence and Production Use\n");
    printf("Supports arbitrary polygons with comprehensive error handling\n\n");
    
    TransformResult result = runInteractiveSession();
    if (result != TRANSFORM_SUCCESS) {
        fprintf(stderr, "Program terminated with error code: %d\n", result);
        return EXIT_FAILURE;
    }
    
    return EXIT_SUCCESS;
}

// Enhanced polygon creation with comprehensive validation
TransformResult createPolygon(Polygon *poly, int numVertices) {
    if (!poly) return TRANSFORM_INVALID_INPUT;
    if (numVertices < MIN_VERTICES || numVertices > MAX_VERTICES) {
        return TRANSFORM_INVALID_INPUT;
    }
    
    // Initialize structure
    memset(poly, 0, sizeof(Polygon));
    poly->numVertices = numVertices;
    
    // Allocate memory with error checking
    poly->vertices = (Point*)calloc(numVertices, sizeof(Point));
    if (!poly->vertices) {
        fprintf(stderr, "Memory allocation failed: %s\n", strerror(errno));
        return TRANSFORM_MEMORY_ERROR;
    }
    
    // Get user input with validation
    printf("Enter coordinates for %d vertices (x y pairs):\n", numVertices);
    for (int i = 0; i < numVertices; i++) {
        char prompt[64];
        snprintf(prompt, sizeof(prompt), "Vertex %d (x y): ", i + 1);
        
        double x, y;
        printf("%s", prompt);
        if (scanf("%lf %lf", &x, &y) != 2) {
            fprintf(stderr, "Invalid input format\n");
            destroyPolygon(poly);
            return TRANSFORM_INVALID_INPUT;
        }
        
        // Validate coordinate bounds
        if (validateInput(x, MIN_COORDINATE, MAX_COORDINATE) != TRANSFORM_SUCCESS ||
            validateInput(y, MIN_COORDINATE, MAX_COORDINATE) != TRANSFORM_SUCCESS) {
            fprintf(stderr, "Coordinates out of bounds\n");
            destroyPolygon(poly);
            return TRANSFORM_BOUNDS_ERROR;
        }
        
        poly->vertices[i].x = x;
        poly->vertices[i].y = y;
    }
    
    // Calculate polygon properties
    TransformResult propResult = calculatePolygonProperties(poly);
    if (propResult != TRANSFORM_SUCCESS) {
        destroyPolygon(poly);
        return propResult;
    }
    
    poly->isValid = 1;
    return TRANSFORM_SUCCESS;
}

// Safe polygon destruction
void destroyPolygon(Polygon *poly) {
    if (poly && poly->vertices) {
        free(poly->vertices);
        poly->vertices = NULL;
        poly->numVertices = 0;
        poly->isValid = 0;
    }
}

// Safe polygon copying
TransformResult copyPolygon(const Polygon *src, Polygon *dest) {
    if (!src || !dest || !src->isValid) return TRANSFORM_INVALID_INPUT;
    
    // Allocate memory for destination
    dest->numVertices = src->numVertices;
    dest->vertices = (Point*)calloc(src->numVertices, sizeof(Point));
    if (!dest->vertices) {
        return TRANSFORM_MEMORY_ERROR;
    }
    
    // Copy data
    memcpy(dest->vertices, src->vertices, src->numVertices * sizeof(Point));
    dest->centroid = src->centroid;
    dest->area = src->area;
    dest->isValid = 1;
    
    return TRANSFORM_SUCCESS;
}

// Comprehensive polygon validation
TransformResult validatePolygon(const Polygon *poly) {
    if (!poly || !poly->vertices || poly->numVertices < MIN_VERTICES) {
        return TRANSFORM_INVALID_INPUT;
    }
    
    // Check for degenerate cases
    int collinearCount = 0;
    for (int i = 0; i < poly->numVertices; i++) {
        Point p1 = poly->vertices[i];
        Point p2 = poly->vertices[(i + 1) % poly->numVertices];
        Point p3 = poly->vertices[(i + 2) % poly->numVertices];
        
        // Check collinearity using cross product
        double cross = (p2.x - p1.x) * (p3.y - p1.y) - (p2.y - p1.y) * (p3.x - p1.x);
        if (fabs(cross) < EPSILON) collinearCount++;
    }
    
    if (collinearCount == poly->numVertices) {
        return TRANSFORM_INVALID_INPUT; // Degenerate polygon
    }
    
    return TRANSFORM_SUCCESS;
}

// Calculate polygon properties for optimization and validation
TransformResult calculatePolygonProperties(Polygon *poly) {
    if (!poly || !poly->vertices) return TRANSFORM_INVALID_INPUT;
    
    // Calculate centroid
    poly->centroid = calculateCentroid(poly);
    
    // Calculate area using shoelace formula
    double area = 0.0;
    for (int i = 0; i < poly->numVertices; i++) {
        int j = (i + 1) % poly->numVertices;
        area += poly->vertices[i].x * poly->vertices[j].y;
        area -= poly->vertices[j].x * poly->vertices[i].y;
    }
    poly->area = fabs(area) / 2.0;
    
    return TRANSFORM_SUCCESS;
}

// Enhanced translation with bounds checking
TransformResult translate(const Polygon *src, Polygon *dest, double tx, double ty) {
    if (!src || !dest || !src->isValid) return TRANSFORM_INVALID_INPUT;
    
    TransformResult result = copyPolygon(src, dest);
    if (result != TRANSFORM_SUCCESS) return result;
    
    Matrix3x3 matrix = createTranslationMatrix(tx, ty);
    printMatrix(&matrix, "Translation Matrix");
    
    for (int i = 0; i < dest->numVertices; i++) {
        double newX = dest->vertices[i].x + tx;
        double newY = dest->vertices[i].y + ty;
        
        // Bounds checking
        if (validateInput(newX, MIN_COORDINATE, MAX_COORDINATE) != TRANSFORM_SUCCESS ||
            validateInput(newY, MIN_COORDINATE, MAX_COORDINATE) != TRANSFORM_SUCCESS) {
            destroyPolygon(dest);
            return TRANSFORM_BOUNDS_ERROR;
        }
        
        dest->vertices[i].x = newX;
        dest->vertices[i].y = newY;
    }
    
    return calculatePolygonProperties(dest);
}

// Enhanced scaling with mathematical validation
TransformResult scale(const Polygon *src, Polygon *dest, double sx, double sy, const Point *pivot) {
    if (!src || !dest || !src->isValid || !pivot) return TRANSFORM_INVALID_INPUT;
    
    // Validate scaling factors
    if (doubleEquals(sx, 0.0) || doubleEquals(sy, 0.0)) {
        fprintf(stderr, "Warning: Zero scaling factor will collapse polygon\n");
    }
    if (fabs(sx) > 1000.0 || fabs(sy) > 1000.0) {
        return TRANSFORM_BOUNDS_ERROR;
    }
    
    TransformResult result = copyPolygon(src, dest);
    if (result != TRANSFORM_SUCCESS) return result;
    
    Matrix3x3 matrix = createScalingMatrix(sx, sy);
    printMatrix(&matrix, "Scaling Matrix");
    
    for (int i = 0; i < dest->numVertices; i++) {
        double tempX = dest->vertices[i].x - pivot->x;
        double tempY = dest->vertices[i].y - pivot->y;
        
        dest->vertices[i].x = tempX * sx + pivot->x;
        dest->vertices[i].y = tempY * sy + pivot->y;
        
        // Bounds validation
        if (validateInput(dest->vertices[i].x, MIN_COORDINATE, MAX_COORDINATE) != TRANSFORM_SUCCESS ||
            validateInput(dest->vertices[i].y, MIN_COORDINATE, MAX_COORDINATE) != TRANSFORM_SUCCESS) {
            destroyPolygon(dest);
            return TRANSFORM_BOUNDS_ERROR;
        }
    }
    
    return calculatePolygonProperties(dest);
}

// Enhanced rotation with angle normalization
TransformResult rotate(const Polygon *src, Polygon *dest, double angleRadians, const Point *pivot) {
    if (!src || !dest || !src->isValid || !pivot) return TRANSFORM_INVALID_INPUT;
    
    // Normalize angle to prevent precision loss
    angleRadians = normalizeAngle(angleRadians);
    
    TransformResult result = copyPolygon(src, dest);
    if (result != TRANSFORM_SUCCESS) return result;
    
    double cosA = cos(angleRadians);
    double sinA = sin(angleRadians);
    
    Matrix3x3 matrix = createRotationMatrix(angleRadians);
    printMatrix(&matrix, "Rotation Matrix");
    
    for (int i = 0; i < dest->numVertices; i++) {
        double tempX = dest->vertices[i].x - pivot->x;
        double tempY = dest->vertices[i].y - pivot->y;
        
        dest->vertices[i].x = tempX * cosA - tempY * sinA + pivot->x;
        dest->vertices[i].y = tempX * sinA + tempY * cosA + pivot->y;
    }
    
    return calculatePolygonProperties(dest);
}

// Enhanced reflection about y = mx + c
TransformResult reflect(const Polygon *src, Polygon *dest, double m, double c) {
    if (!src || !dest || !src->isValid) return TRANSFORM_INVALID_INPUT;
    
    TransformResult result = copyPolygon(src, dest);
    if (result != TRANSFORM_SUCCESS) return result;
    
    double angle = atan(m);
    double cos2 = cos(2 * angle);
    double sin2 = sin(2 * angle);
    
    Matrix3x3 matrix;
    matrix.m[0][0] = cos2;  matrix.m[0][1] = sin2;   matrix.m[0][2] = 0;
    matrix.m[1][0] = sin2;  matrix.m[1][1] = -cos2;  matrix.m[1][2] = 0;
    matrix.m[2][0] = 0;     matrix.m[2][1] = 0;      matrix.m[2][2] = 1;
    
    printMatrix(&matrix, "Reflection Matrix");
    
    for (int i = 0; i < dest->numVertices; i++) {
        double x = dest->vertices[i].x;
        double y = dest->vertices[i].y - c;  // Translate for intercept
        
        dest->vertices[i].x = x * cos2 + y * sin2;
        dest->vertices[i].y = x * sin2 - y * cos2 + c;  // Reflect and translate back
    }
    
    return calculatePolygonProperties(dest);
}

// Enhanced shearing function
TransformResult shear(const Polygon *src, Polygon *dest, double shx, double shy) {
    if (!src || !dest || !src->isValid) return TRANSFORM_INVALID_INPUT;
    
    TransformResult result = copyPolygon(src, dest);
    if (result != TRANSFORM_SUCCESS) return result;
    
    Matrix3x3 matrix = createShearMatrix(shx, shy);
    printMatrix(&matrix, "Shearing Matrix");
    
    for (int i = 0; i < dest->numVertices; i++) {
        double x = dest->vertices[i].x;
        double y = dest->vertices[i].y;
        
        dest->vertices[i].x = x + shx * y;
        dest->vertices[i].y = shy * x + y;
    }
    
    return calculatePolygonProperties(dest);
}

// Enhanced matrix operations
Matrix3x3 createIdentityMatrix(void) {
    Matrix3x3 matrix = {{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}};
    return matrix;
}

Matrix3x3 createTranslationMatrix(double tx, double ty) {
    Matrix3x3 matrix = createIdentityMatrix();
    matrix.m[0][2] = tx;
    matrix.m[1][2] = ty;
    return matrix;
}

Matrix3x3 createScalingMatrix(double sx, double sy) {
    Matrix3x3 matrix = createIdentityMatrix();
    matrix.m[0][0] = sx;
    matrix.m[1][1] = sy;
    return matrix;
}

Matrix3x3 createRotationMatrix(double angleRadians) {
    Matrix3x3 matrix = createIdentityMatrix();
    double cosA = cos(angleRadians);
    double sinA = sin(angleRadians);
    
    matrix.m[0][0] = cosA;  matrix.m[0][1] = -sinA;
    matrix.m[1][0] = sinA;  matrix.m[1][1] = cosA;
    return matrix;
}

Matrix3x3 createShearMatrix(double shx, double shy) {
    Matrix3x3 matrix = createIdentityMatrix();
    matrix.m[0][1] = shx;
    matrix.m[1][0] = shy;
    return matrix;
}

Matrix3x3 multiplyMatrices(const Matrix3x3 *a, const Matrix3x3 *b) {
    Matrix3x3 result;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            result.m[i][j] = 0;
            for (int k = 0; k < 3; k++) {
                result.m[i][j] += a->m[i][k] * b->m[k][j];
            }
        }
    }
    return result;
}

// Utility functions for robustness
double normalizeAngle(double angleRadians) {
    while (angleRadians > PI) angleRadians -= 2 * PI;
    while (angleRadians < -PI) angleRadians += 2 * PI;
    return angleRadians;
}

int doubleEquals(double a, double b) {
    return fabs(a - b) < EPSILON;
}

TransformResult validateInput(double value, double min, double max) {
    if (isnan(value) || isinf(value) || value < min || value > max) {
        return TRANSFORM_INVALID_INPUT;
    }
    return TRANSFORM_SUCCESS;
}

Point calculateCentroid(const Polygon *poly) {
    Point centroid = {0.0, 0.0};
    if (!poly || poly->numVertices == 0) return centroid;
    
    for (int i = 0; i < poly->numVertices; i++) {
        centroid.x += poly->vertices[i].x;
        centroid.y += poly->vertices[i].y;
    }
    
    centroid.x /= poly->numVertices;
    centroid.y /= poly->numVertices;
    return centroid;
}

void printMatrix(const Matrix3x3 *matrix, const char *name) {
    printf("\n%s:\n", name);
    for (int i = 0; i < 3; i++) {
        printf("[ ");
        for (int j = 0; j < 3; j++) {
            printf("%8.3f ", matrix->m[i][j]);
        }
        printf("]\n");
    }
    printf("\n");
}

void displayPolygon(const Polygon *poly, const char *title) {
    if (!poly || !poly->isValid) {
        printf("%s: Invalid polygon\n", title);
        return;
    }
    
    printf("\n%s:\n", title);
    printf("Vertices: %d, Area: %.3f\n", poly->numVertices, poly->area);
    printf("Centroid: (%.3f, %.3f)\n", poly->centroid.x, poly->centroid.y);
    
    for (int i = 0; i < poly->numVertices; i++) {
        printf("V%d: (%.3f, %.3f)\n", i + 1, 
               poly->vertices[i].x, poly->vertices[i].y);
    }
}

// Enhanced interactive session with robust error handling
TransformResult runInteractiveSession(void) {
    Polygon original, transformed;
    memset(&original, 0, sizeof(Polygon));
    memset(&transformed, 0, sizeof(Polygon));
    
    int numVertices;
    printf("Enter number of vertices (3-%d): ", MAX_VERTICES);
    if (scanf("%d", &numVertices) != 1) {
        fprintf(stderr, "Invalid input\n");
        return TRANSFORM_INVALID_INPUT;
    }
    
    TransformResult result = createPolygon(&original, numVertices);
    if (result != TRANSFORM_SUCCESS) {
        fprintf(stderr, "Failed to create polygon\n");
        return result;
    }
    
    displayPolygon(&original, "Original Polygon");
    
    int choice;
    do {
        displayMenu();
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Invalid input\n");
            continue;
        }
        
        switch (choice) {
            case 1: {
                double tx, ty;
                if (getUserInput("Enter tx: ", &tx) == TRANSFORM_SUCCESS &&
                    getUserInput("Enter ty: ", &ty) == TRANSFORM_SUCCESS) {
                    result = translate(&original, &transformed, tx, ty);
                    if (result == TRANSFORM_SUCCESS) {
                        displayPolygon(&transformed, "After Translation");
                        destroyPolygon(&transformed);
                    } else {
                        fprintf(stderr, "Translation failed with error %d\n", result);
                    }
                }
                break;
            }
            case 2: {
                double sx, sy;
                if (getUserInput("Enter sx: ", &sx) == TRANSFORM_SUCCESS &&
                    getUserInput("Enter sy: ", &sy) == TRANSFORM_SUCCESS) {
                    result = scale(&original, &transformed, sx, sy, &original.centroid);
                    if (result == TRANSFORM_SUCCESS) {
                        displayPolygon(&transformed, "After Scaling");
                        destroyPolygon(&transformed);
                    } else {
                        fprintf(stderr, "Scaling failed with error %d\n", result);
                    }
                }
                break;
            }
            case 3: {
                double angle;
                if (getUserInput("Enter angle (degrees): ", &angle) == TRANSFORM_SUCCESS) {
                    double angleRad = angle * PI / 180.0;
                    result = rotate(&original, &transformed, angleRad, &original.centroid);
                    if (result == TRANSFORM_SUCCESS) {
                        displayPolygon(&transformed, "After Rotation");
                        destroyPolygon(&transformed);
                    } else {
                        fprintf(stderr, "Rotation failed with error %d\n", result);
                    }
                }
                break;
            }
            case 4: {
                double m, c;
                if (getUserInput("Enter m for line y=mx+c: ", &m) == TRANSFORM_SUCCESS &&
                    getUserInput("Enter c for line y=mx+c: ", &c) == TRANSFORM_SUCCESS) {
                    result = reflect(&original, &transformed, m, c);
                    if (result == TRANSFORM_SUCCESS) {
                        displayPolygon(&transformed, "After Reflection");
                        destroyPolygon(&transformed);
                    } else {
                        fprintf(stderr, "Reflection failed with error %d\n", result);
                    }
                }
                break;
            }
            case 5: {
                double shx, shy;
                if (getUserInput("Enter shx: ", &shx) == TRANSFORM_SUCCESS &&
                    getUserInput("Enter shy: ", &shy) == TRANSFORM_SUCCESS) {
                    result = shear(&original, &transformed, shx, shy);
                    if (result == TRANSFORM_SUCCESS) {
                        displayPolygon(&transformed, "After Shearing");
                        destroyPolygon(&transformed);
                    } else {
                        fprintf(stderr, "Shearing failed with error %d\n", result);
                    }
                }
                break;
            }
            case 6: {
                // Composite transformation: Rotate then scale
                double angle, sx, sy;
                if (getUserInput("Enter rotation angle (degrees): ", &angle) == TRANSFORM_SUCCESS &&
                    getUserInput("Enter sx: ", &sx) == TRANSFORM_SUCCESS &&
                    getUserInput("Enter sy: ", &sy) == TRANSFORM_SUCCESS) {
                    
                    Polygon temp;
                    double angleRad = angle * PI / 180.0;
                    
                    // First rotate
                    result = rotate(&original, &temp, angleRad, &original.centroid);
                    if (result == TRANSFORM_SUCCESS) {
                        // Then scale
                        result = scale(&temp, &transformed, sx, sy, &temp.centroid);
                        if (result == TRANSFORM_SUCCESS) {
                            displayPolygon(&transformed, "After Composite (Rotate then Scale)");
                            destroyPolygon(&transformed);
                        }
                        destroyPolygon(&temp);
                    }
                    
                    if (result != TRANSFORM_SUCCESS) {
                        fprintf(stderr, "Composite transformation failed with error %d\n", result);
                    }
                }
                break;
            }
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 0);
    
    destroyPolygon(&original);
    return TRANSFORM_SUCCESS;
}

void displayMenu(void) {
    printf("\n=== TRANSFORMATION MENU ===\n");
    printf("1. Translate\n");
    printf("2. Scale (about centroid)\n");
    printf("3. Rotate (about centroid)\n");
    printf("4. Reflect (about line y=mx+c)\n");
    printf("5. Shear\n");
    printf("6. Composite (Rotate then Scale)\n");
    printf("0. Exit\n");
}

TransformResult getUserInput(const char *prompt, double *value) {
    printf("%s", prompt);
    if (scanf("%lf", value) != 1) {
        fprintf(stderr, "Invalid input format\n");
        return TRANSFORM_INVALID_INPUT;
    }
    return TRANSFORM_SUCCESS;
}