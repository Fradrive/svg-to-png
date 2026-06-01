//! @file shape.hpp
#ifndef __svg_SVGElements_hpp__
#define __svg_SVGElements_hpp__


#include "Color.hpp"
#include "Point.hpp"
#include "PNGImage.hpp"
#include <vector>
#include <string>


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
        virtual void rotate(const Point &origin, int angle) = 0;
        virtual void scale(const Point &origin, int factor) = 0;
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
        void rotate(const Point &origin, int degrees) override; //roda
        void scale(const Point &origin, int v) override; //escalar elem
        SVGElement *clone() const override;


    protected: //para circle 
        Color fill;
        Point center;
        Point radius;
    };


    class Circle : public Ellipse          
    {
    public:                                
        Circle(const Color &fill, const Point &center, int radius); //tem 1 raio
    };


    class Polyline : public SVGElement
    {
    public:
        Polyline(const std::vector<Point> &points, const Color &stroke);
        void draw(PNGImage &img) const override;
        void translate(const Point &t) override;
        void rotate(const Point &origin, int angle) override;
        void scale(const Point &origin, int factor) override;
        SVGElement *clone() const override;


    protected:
        std::vector<Point> points;
        Color stroke;
    };


    class Line : public Polyline           
    {
    public:
        Line(const Point &start, const Point &end, const Color &stroke);
    };


    class Polygon : public Polyline        
    {
    public:
        Polygon(const std::vector<Point> &points, const Color &fill);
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


    class Group : public SVGElement
    {
    public:
        Group(const std::vector<SVGElement *> &elements);
        ~Group();  // apaga os filhos 
        /*Group::~Group() {
    for (SVGElement *e : elements)
        delete e;
}*/
        void draw(PNGImage &img) const override;
        void translate(const Point &t) override;
        void rotate(const Point &origin, int angle) override;
        void scale(const Point &origin, int factor) override;
        SVGElement *clone() const override;


    private:
        std::vector<SVGElement *> elements;
    };
}
#endif