📘 CMU 15-462 — FULL PIPELINE ROADMAP (STEP-BY-STEP)
🔵 PHASE 1 — DrawSVG (2D Software Rasterizer)
Step 0 — Setup
Create project (C++)
Create framebuffer:
width, height
std::vector<uint8_t> (RGBA)
Implement:
clear()
setPixel(x, y, color)
Step 1 — Line Rasterization
Implement Bresenham’s algorithm
Handle all octants
Clip to screen bounds
Step 2 — Triangle Rasterization
Define triangle (3 vertices in float)
Compute bounding box
Loop pixels inside bbox
For each pixel:
Sample at (x + 0.5, y + 0.5)
Compute edge functions
Perform inside test
If inside:
Fill pixel
Step 3 — Barycentric Coordinates
Compute triangle area
Compute weights (alpha, beta, gamma)
Normalize weights
Use weights to interpolate:
Color
Step 4 — Supersampling (SSAA)
Create higher resolution buffer:
(2x2 or 4x4 per pixel)
Rasterize into sample buffer
Downsample:
Average samples → final framebuffer
Step 5 — 2D Transform System
Implement Mat3
Implement:
Translation
Rotation
Scale
Create transform stack:
push / pop
Apply transform to vertices before rasterization
Step 6 — Primitives
Lines → already done
Triangles → already done
Polygons:
Implement triangulation (ear clipping)
Step 7 — Alpha Blending
Read existing pixel (dst)
Blend with new pixel (src):
out = src * alpha + dst * (1 - alpha)
DONE: Phase 1 Complete
🔵 PHASE 2 — MeshEdit (Geometry Processing)
Step 1 — Core Data Structures
Define:
Vertex
HalfEdge
Edge
Face
Setup pointers:
halfedge → next
halfedge → twin
halfedge → vertex
halfedge → face
Step 2 — Build Mesh
Load simple mesh (triangle / quad)
Link all half-edges properly
Verify connectivity
Step 3 — Edge Flip
Pick an edge
Rewire:
2 triangles → flip diagonal
Update all pointers correctly
Step 4 — Edge Split
Insert new vertex in edge
Create new edges + faces
Fix connectivity
Step 5 — Loop Subdivision
Compute new vertex positions:
old vertices
edge midpoints
Rebuild mesh with new topology
Step 6 — Mesh Simplification
Compute Quadric Error for each vertex
Collapse edges based on cost
Update mesh
DONE: Phase 2 Complete
🔴 PHASE 3 — PathTracer (Ray Tracing)
Step 1 — Ray Structure
Define:
origin
direction
Step 2 — Camera Rays
For each pixel:
Generate ray from camera
Map pixel → world space
Step 3 — Intersection Tests
Ray vs sphere
Ray vs triangle
Step 4 — Closest Hit
Loop all objects
Keep nearest intersection
Step 5 — Shading (Basic)
Compute:
normal
light direction
Apply simple lighting
Step 6 — BVH
Build bounding boxes
Recursively split objects
Traverse BVH for intersection
Step 7 — Global Illumination
Recursive ray bounce
Monte Carlo sampling
Accumulate color
DONE: Phase 3 Complete
🟣 PHASE 4 — Animation
Step 1 — Splines
Implement Catmull-Rom interpolation
Evaluate position over time
Step 2 — Skeleton
Define bone hierarchy
Store transforms per bone
Step 3 — Forward Kinematics
Propagate transforms:
parent → child
Step 4 — Inverse Kinematics
Solve joint angles for target position
Step 5 — Skinning
Assign weights to vertices
Compute final position:
v_final = Σ(weight_i * transform_i * v)
DONE: Phase 4 Complete