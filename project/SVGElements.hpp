//! @file shape.hpp
#ifndef __svg_SVGElements_hpp__ //
#define __svg_SVGElements_hpp__

#include "Color.hpp"
#include "Point.hpp"
#include "PNGImage.hpp"
#include <vector>
#include <string>

using namespace std;

namespace svg
{
    class SVGElement
    {

    public:
        SVGElement();
        virtual ~SVGElement();
        virtual void draw(PNGImage &img) const = 0;
        //transformaçoes 
        virtual void translate(const Point &t) = 0;
        virtual void rotate(int angle, const Point &origin) = 0;
        virtual void scale(int factor, const Point &origin) = 0;
        //clone - necessario para <use>
        virtual SVGElement *clone() const = 0;
    };

    // Declaration of namespace functions
    // readSVG -> implement it in readSVG.cpp
    // convert -> already given (DO NOT CHANGE) in convert.cpp

    void readSVG(const std::string &svg_file,
                 Point &dimensions,
                 std::vector<SVGElement *> &svg_elements);
    void convert(const std::string &svg_file,
                 const std::string &png_file);

    class Ellipse : public SVGElement
    {
    public:
        Ellipse(const Color &fill, const Point &center, const Point &radius); //tem 2 raios
        void draw(PNGImage &img) const override;
        void translate(const Point &t) override; //move elem
        void rotate(int angle, const Point &origin) override; //roda
        void scale(int factor, const Point &origin) override; //escalar elem
        SVGElement *clone() const override;

    protected: //para circle 
        Color fill;
        Point center;
        Point radius;
    };

    class Circle : public SVGElement 
    {
        Circle(const Color &fill, const Point &center, int radius); //tem 1 raio
    };

    class Polyline : public SVGElement
    {
    public:
        Polyline(const vector<Point> &points, const Color &stroke);
        void draw(PNGImage &img) const override;
        void translate(const Point &t) override;
        void rotate(int angle, const Point &origin) override;
        void scale(int factor, const Point &origin) override;
        SVGElement *clone() const override;

    protected:
        vector<Point> points;
        Color stroke;
    };

    class Line : public SVGElement
    {
    public:
        Line(const Point &start, const Point &end, const Color &stroke);
    };

    class Polygon : public SVGElement
    {
    public:
        Polygon(const vector<Point> &points, const Color &fill);
        void draw(PNGImage &img) const override;
        SVGElement *clone() const override;

    protected:
        Color fill;
    };

    class Rect : public Polygon
    {
    public:
        Rect(const Point &corner, int width, int height, const Color &fill);
    };

    
}
#endif