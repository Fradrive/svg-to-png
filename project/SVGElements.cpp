#include "SVGElements.hpp"

namespace svg
{
        // These must be defined!
    SVGElement::SVGElement() {}
    SVGElement::~SVGElement() {}

    // Ellipse (initial code provided)
    Ellipse::Ellipse(const Color &fill,
                     const Point &center,
                     const Point &radius)
        : fill(fill), center(center), radius(radius)
    {
    }
    
    void Ellipse::draw(PNGImage &img) const
    {
        img.draw_ellipse(center, radius, fill);
    }

    void Ellipse::translate(const Point &t)
    {
        center = center.translate(t);
    }

    void Ellipse::rotate(const Point &origin, int degrees)
    {
        center = center.rotate(origin, degrees);
    }

    void Ellipse::scale(const Point &origin, int v) 
    {
        center = center.scale(origin, v);
        radius.x *= v;
        radius.y *= v;
    }

    SVGElement* Ellipse::clone() const 
    {
        return new Ellipse(*this);
    }


    Circle::Circle(const Color &fill, const Point &center, int radius)
        : Ellipse(fill, center, Point{radius, radius})
    {
    }


    Polyline::Polyline(const std::vector<Point> &points, const Color &stroke) 
    : points(points), stroke(stroke)
    {
    }

    void Polyline::draw(PNGImage &img) const
    {   
        if (points.size() < 2) return;
        for (size_t i = 0; i < points.size() - 1; ++i) {
            img.draw_line(points[i], points[i + 1], stroke);
        }
    }

    void Polyline::translate(const Point &t) 
    {
        for (Point &p : points) {
            p = p.translate(t);
        }
    }

    void Polyline::rotate(const Point &origin, int degrees)
    {
        for (Point &p : points) {
            p = p.rotate(origin, degrees);
        }
    }

    void Polyline::scale(const Point &origin, int v) 
    {
        for (Point &p : points) {
            p = p.scale(origin, v);
        }
    }

    SVGElement *Polyline::clone() const 
    {
        return new Polyline(*this);
    }   


    Line::Line(const Point &start, const Point &end, const Color &fill) 
        : Polyline({start, end}, fill) 
    {
    }


    Polygon::Polygon(const std::vector<Point> &points, const Color &fill)
        : Polyline(points, Color{0,0,0}) , fill(fill)
    {
    }

    void Polygon::draw(PNGImage &img) const
    {
        if (points.size() < 3) return;

        img.draw_polygon(points, fill);
    }

    SVGElement* Polygon::clone() const
    {
        return new Polygon(*this);
    }


    Rect::Rect(const Point &corner, int width, int height, const Color &fill)
    : Polygon({corner,
               Point{corner.x + width - 1, corner.y},
               Point{corner.x + width - 1, corner.y + height - 1},
               Point{corner.x, corner.y + height - 1}}, fill)
    {
    }


    Group::Group(const std::vector<SVGElement *> &elements) 
        : elements(elements) 
    {
    }

    Group::~Group()
    {
        for (SVGElement *e : elements) {
            delete e;
        }
        elements.clear();
    }

    void Group::draw(PNGImage &img) const
    {
        for (const SVGElement *e : elements) {
            e->draw(img);
        }
    }

    void Group::translate(const Point &t)
    {
        for (SVGElement *e : elements) {
            e->translate(t);
        }
    }

    void Group::rotate(const Point &origin, int degrees)
    {
        for (SVGElement *e : elements) {
            e->rotate(origin, degrees);
        }
    }

    void Group::scale(const Point &origin, int v)
    {
        for (SVGElement *e : elements) {
            e->scale(origin, v);
        }
    }

    SVGElement* Group::clone() const
    {
        std::vector<SVGElement *> cloned_elements;
        cloned_elements.reserve(elements.size());

        for (const SVGElement *e : elements) {
            cloned_elements.push_back(e->clone());
        }

        return new Group(cloned_elements);
    }
}