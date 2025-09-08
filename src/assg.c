#include "vector.h"
#include "spheres.h"
#include "color.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

Vec3 camera = {.x = 0, .y = 0,.z = 0};
Vec3 viewport = {.x = 0, .y = 0, .z = 0};

struct Light {
    Vec3 position;
    float brightness;
} lightSource;

World world;

Vec3 rayDirection(float i, float j, float imageWidth, float imageHeight,
                  float viewportWidth, float viewportHeight, float focalLength) {
    // Convert pixel (i, j) to viewport coordinates
    float x = (i - imageWidth / 2) * (viewportWidth / imageWidth);
    float y = (j - imageHeight / 2) * (viewportHeight / imageHeight);
    float z = -focalLength; // Viewport is in negative z-axis direction

    Vec3 dir = {x, y, z};
    return normalize(subtract(dir, camera));
}

Vec3 calculateLighting(Sphere *sphere, Vec3 intersectionPoint, Vec3 lightPos, float brightness, Vec3 surfaceNormal) {
    Vec3 lightDir = normalize(subtract(lightPos, intersectionPoint));
    float dotProduct = fmaxf(dot(lightDir, surfaceNormal), 0.0f);
    float distanceSquared = distance2(lightPos, intersectionPoint);

    float I0 = brightness * (dotProduct / distanceSquared);
    float I = fminf(1.0f, I0); // Clamp intensity to a maximum of 1

    return scalarMultiply(I, sphere->color);
}

int isInShadow(Vec3 point, Vec3 lightDir, World *world, Sphere *currentSphere) {
    // Offset the intersection point slightly to avoid self-shadowing
    Vec3 offset = scalarMultiply(0.001f, lightDir);
    Vec3 shadowOrigin = add(point, offset);

    // Calculate the distance to the light source
    float maxDistance = length(subtract(lightSource.position, shadowOrigin));

    for (int i = 0; i < world->size; i++) {
        Sphere *sphere = world->spheres[i];
        if (sphere == currentSphere) continue; // Skip the current sphere

        float t;
        if (doesIntersect(sphere, shadowOrigin, lightDir, &t)) {
            // Check if the intersection point is closer than the light source
            if (t > 0 && t < maxDistance) {
                return 1; // Shadow detected
            }
        }
    }

    return 0; // No shadow
}

int input = 0;

int main(int argc, char *argv[]) {
    if (argc != 3) {
        exit(EXIT_FAILURE);
    }

    worldInit(&world);

    int imageWidth, imageHeight;
    float aspectRatio, viewportHeight, viewportWidth, focalLength;
    FILE *inputFile = fopen(argv[1], "r");

    FILE *outputFile = fopen(argv[2], "w");

    // Get img W/H
    input = fscanf(inputFile, "%d %d", &imageWidth, &imageHeight);
    aspectRatio = ((float) imageWidth) / ((float) imageHeight);

    // Get Viewport H/W
    input = fscanf(inputFile,"%f", &viewportHeight);
    viewportWidth = viewportHeight * aspectRatio;

    // Focal Length
    input = fscanf(inputFile, "%f", &focalLength);

    // Light Position / Brightness
    input = fscanf(inputFile, "%f %f %f", &lightSource.position.x, &lightSource.position.y, &lightSource.position.z);
    input = fscanf(inputFile, "%f", &lightSource.brightness);

    // num of colors
    int numOfColors;
    input = fscanf(inputFile, "%d", &numOfColors);

    unsigned int Colors[numOfColors];

    for (int i = 0; i < numOfColors; i++) {
        unsigned int colorHex;
        input = fscanf(inputFile, "%x", &colorHex);
        Colors[i] = colorHex;
    }

    qsort(Colors, numOfColors, sizeof(unsigned int), compareColor);

    // bg stuff
    Vec3 bgCol = {0, 0, 0};
    int bgColIndex;
    input = fscanf(inputFile, "%d", &bgColIndex);


    // num of spheres
    int numOfSpheres;
    input = fscanf(inputFile, "%d", &numOfSpheres);

    for (int i = 0; i < numOfSpheres; i++) {
        Vec3 spherePos;
        input = fscanf(inputFile, "%f %f %f", &spherePos.x, &spherePos.y, &spherePos.z);

        float radius;
        input = fscanf(inputFile, "%f", &radius);

        int colorIndex;
        input = fscanf(inputFile, "%d", &colorIndex);

     //   Vec3 def = {1, 1, 1};
        Sphere *newSphere = createSphere(radius, spherePos, unpackRGB(Colors[colorIndex]));
        addSphere(&world, newSphere);
    }
    bgCol = unpackRGB(Colors[bgColIndex]);
    (void) bgCol;
    (void) viewportWidth;

    #ifdef MS1
    // Milestone 1
    bgCol = (Vec3) {0, 0, 0};
    Vec3 addTest = add(bgCol, lightSource.position);
    Vec3 subtractTest = subtract(bgCol, lightSource.position);
    Vec3 scalarTest = scalarMultiply(viewportWidth, lightSource.position);
    Vec3 normalizeTest = normalize(lightSource.position);


    fprintf(outputFile, "(%.1f, %.1f, %.1f) + (%.1f, %.1f, %.1f) = (%.1f, %.1f, %.1f)\n",
            bgCol.x, bgCol.y, bgCol.z,
            lightSource.position.x, lightSource.position.y, lightSource.position.z,
            addTest.x, addTest.y, addTest.z
            );

    fprintf(outputFile, "(%.1f, %.1f, %.1f) - (%.1f, %.1f, %.1f) = (%.1f, %.1f, %.1f)\n",
                bgCol.x, bgCol.y, bgCol.z,
                lightSource.position.x, lightSource.position.y, lightSource.position.z,
                subtractTest.x, subtractTest.y, subtractTest.z
                );

    fprintf(outputFile, "%.1f * (%.1f, %.1f, %.1f) = (%.1f, %.1f, %.1f)\n",
               viewportWidth,
               lightSource.position.x, lightSource.position.y, lightSource.position.z,
               scalarTest.x, scalarTest.y, scalarTest.z
               );

    fprintf(outputFile, "normalize(%.1f, %.1f, %.1f) = (%.1f, %.1f, %.1f)\n",
                lightSource.position.x, lightSource.position.y, lightSource.position.z,
                normalizeTest.x, normalizeTest.y, normalizeTest.z
                );

    for (int i = 0; i < numOfSpheres; i++) {
        Sphere currSphere = *world.spheres[i];
        currSphere.color = (Vec3) {1, 1,1 };

        Vec3 scalarDivideTest = scalarDivide(currSphere.color, currSphere.r);
        float dotTest = dot(lightSource.position, currSphere.pos);
        float distanceTest = distance(lightSource.position, currSphere.pos);
        float lengthTest = length(currSphere.pos);
        fprintf(outputFile, "\n");
        fprintf(outputFile, "(%.1f, %.1f, %.1f) / %.1f = (%.1f, %.1f, %.1f)\n",
            currSphere.color.x, currSphere.color.y, currSphere.color.z,
            currSphere.r,
            scalarDivideTest.x, scalarDivideTest.y, scalarDivideTest.z
            );

        fprintf(outputFile, "dot((%.1f, %.1f, %.1f), (%.1f, %.1f, %.1f)) = %.1f\n",
                lightSource.position.x, lightSource.position.y, lightSource.position.z,
                currSphere.pos.x, currSphere.pos.y, currSphere.pos.z,
                dotTest
                );

        fprintf(outputFile, "distance((%.1f, %.1f, %.1f), (%.1f, %.1f, %.1f)) = %.1f\n",
                lightSource.position.x, lightSource.position.y, lightSource.position.z,
                currSphere.pos.x, currSphere.pos.y, currSphere.pos.z,
                distanceTest
                );

        fprintf(outputFile, "length(%.1f, %.1f, %.1f) = %.1f\n",
                currSphere.pos.x, currSphere.pos.y, currSphere.pos.z,
                lengthTest
                );
    }
    #endif

    #ifndef MS1
    fprintf(outputFile, "P3\n%d %d\n255\n", imageWidth, imageHeight);
    #endif

    #ifdef MS2
    // Milestone 2
    for (int j = imageHeight - 1; j >= 0; j--) {
        for (int i = 0; i < imageWidth; i++) {
            Vec3 rayDir = rayDirection(i, j, imageWidth, imageHeight, viewportWidth, viewportHeight, focalLength);
            Vec3 rayPos = camera;

            float tMin = INFINITY;
            Vec3 finalColor = {0, 0, 0}; // def to background color

            Sphere *hitSphere = NULL;
            Vec3 intersectionPoint = {}, surfaceNormal = {};

            for (int k = 0; k < world.size; k++) {
                Sphere *sphere = world.spheres[k];
                float t;
                if (doesIntersect(sphere, rayPos, rayDir, &t) && t < tMin) {
                    tMin = t;
                    hitSphere = sphere;
                    intersectionPoint = scalarMultiply(tMin, rayDir);
                    surfaceNormal = normalize(subtract(intersectionPoint, hitSphere->pos));
                }
            }

            if (hitSphere) {
                hitSphere->color.x = 1, hitSphere->color.y = 1, hitSphere->color.z = 1;

                Vec3 surfaceLightingColor = calculateLighting(hitSphere, intersectionPoint,
                                                                  lightSource.position,
                                                                  lightSource.brightness,
                                                                  surfaceNormal);
                Vec3 lightDir = normalize(subtract(lightSource.position, intersectionPoint));
                if (isInShadow(intersectionPoint, lightDir, &world, hitSphere)) {
                    surfaceLightingColor = scalarMultiply(0.1f, surfaceLightingColor); // scale by shadowFactor
                }
                finalColor = surfaceLightingColor;
            }
            writeColour(outputFile, finalColor);
        }
    }
    #endif

    #ifdef FS
    // Final Submission
    for (int j = imageHeight - 1; j >= 0; j--) {
        for (int i = 0; i < imageWidth; i++) {
            Vec3 finalColor = {0, 0, 0}; // Initialize accumulated color
            int samples = 9;

            for (int sy = 0; sy < 3; sy++) {
                for (int sx = 0; sx < 3; sx++) {
                    // Compute offsets for sub-pixel sampling
                    float u = (i + (sx + 0.5f) / 3.0f);
                    float v = (j + (sy + 0.5f) / 3.0f);

                    Vec3 rayDir = rayDirection(u, v, imageWidth, imageHeight, viewportWidth, viewportHeight, focalLength);
                    Vec3 rayPos = camera;

                    float tMin = INFINITY;
                    Vec3 sampleColor = bgCol; // Default to background color

                    Sphere *hitSphere = NULL;
                    Vec3 intersectionPoint = {}, surfaceNormal = {};

                    // Check for intersections with spheres
                    for (int k = 0; k < world.size; k++) {
                        Sphere *sphere = world.spheres[k];
                        float t;
                        if (doesIntersect(sphere, rayPos, rayDir, &t) && t < tMin) {
                            tMin = t;
                            hitSphere = sphere;
                            intersectionPoint = scalarMultiply(tMin, rayDir);
                            surfaceNormal = normalize(subtract(intersectionPoint, hitSphere->pos));
                        }
                    }

                    if (hitSphere) {
                        Vec3 surfaceLightingColor = calculateLighting(hitSphere, intersectionPoint,
                                                                      lightSource.position,
                                                                      lightSource.brightness,
                                                                      surfaceNormal);
                        Vec3 lightDir = normalize(subtract(lightSource.position, intersectionPoint));

                        if (isInShadow(intersectionPoint, lightDir, &world, hitSphere)) {

                            surfaceLightingColor = scalarMultiply(0.1f, surfaceLightingColor); // Scale by shadow factor
                        }
                        sampleColor = surfaceLightingColor;
                    }

                    // Accumulate the sampled color
                    finalColor = add(finalColor, sampleColor);

                }
            }

            // Average the accumulated color
            finalColor = scalarDivide(finalColor, samples);

            // Write the averaged color to the output file
            writeColour(outputFile, finalColor);
        }
    }
    #endif

    freeWorld(&world);
    fclose(inputFile);
    fclose(outputFile);
    exit(EXIT_SUCCESS);
}
