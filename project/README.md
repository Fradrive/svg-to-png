# Programming project

## Group elements

- up202506958 Francisco Manuel Souto Seixas
- up202504163 Afonso Castro Vieira de Abreu Herdeiro
- up202506957 Francisco Manuel de Vasconcelos Pais e Almiro Ferreira


## Accomplished tasks

Brief summary of what you implemented.

Começamos por conectar os computador ao repositório no GitHub svg-to-png.

//REVER!!!!!
SVGElements.hpp 
This header defines the full class hierarchy used to represent SVG elements, providing the foundation for parsing SVG files and rendering them as PNG images.

Ellipse is the main shape class, holding a fill color, a center point, and two radii. Its members are protected so that Circle can reuse them directly

Circle is just an ellipse where both radii are the same, so there's no point in reimplementing anything.

Polyline stores a list of points and a stroke color, connecting them with line segments. Line builds on top of it taking just two points — start and end.

Polygon also extends Polyline but closes the shape and fills it, overriding draw and adding a fill color. 

Rect then wraps Polygon, computing the four corners from a top-left point, a width, and a height.

Group is a container that holds multiple elements and forwards every operation to each of them. It owns its children — the destructor deletes them all — and clone does a full deep copy to make sure no two groups ever share the same child pointers.






SVGElements.cpp

readSVG.cpp