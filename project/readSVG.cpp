#include <iostream>
#include <sstream>
#include <map>
#include "SVGElements.hpp"
#include "external/tinyxml2/tinyxml2.h"



using namespace std;
using namespace tinyxml2;



namespace svg
{
    vector<Point> parse_points(const string &str)
    {
        vector<Point> points;
        istringstream ss(str);
        int x, y;
        char sep;
        while (ss >> x >> sep >> y)
        {
            points.push_back({x, y});
            while (ss.peek() == ',' || ss.peek() == ' ')
                ss.ignore();
        }
        return points;
    }



    void apply_transform(SVGElement *elem, const char *transform_str, const char *origin_str)
    {
        if (transform_str == nullptr) return;
        string t = transform_str;


        int ox = 0, oy = 0;
        if (origin_str != nullptr)
        {
            if (sscanf(origin_str, "%d,%d", &ox, &oy) < 2)
                sscanf(origin_str, "%d %d", &ox, &oy);
        }


        if (t.find("translate") != string::npos)
        {
            int x = 0, y = 0;
            if (sscanf(t.c_str(), "translate(%d,%d)", &x, &y) < 2)
                sscanf(t.c_str(), "translate(%d %d)", &x, &y);
            elem->translate(Point{x, y});
        }
        else if (t.find("rotate") != string::npos)
        {
            int angle = 0, cx = ox, cy = oy;
            if (sscanf(t.c_str(), "rotate(%d,%d,%d)", &angle, &cx, &cy) < 3)
                sscanf(t.c_str(), "rotate(%d %d %d)", &angle, &cx, &cy);
            elem->rotate(Point{cx, cy}, angle);
        }
        else if (t.find("scale") != string::npos)
        {
            int v = 0, cx = ox, cy = oy;
            if (sscanf(t.c_str(), "scale(%d,%d,%d)", &v, &cx, &cy) < 3)
                sscanf(t.c_str(), "scale(%d %d %d)", &v, &cx, &cy);
            elem->scale(Point{cx, cy}, v);
        }
    }



    SVGElement *parse_element(XMLElement *e, map<string, SVGElement *> &id_map)
    {
        string tag = e->Name();
        SVGElement *elem = nullptr;

        if (tag == "circle")
        {
            Color fill   = parse_color(e->Attribute("fill"));
            Point center = {e->IntAttribute("cx"), e->IntAttribute("cy")};
            int radius   = e->IntAttribute("r");
            elem = new Circle(fill, center, radius);
        }
        else if (tag == "ellipse")
        {
            Color fill   = parse_color(e->Attribute("fill"));
            Point center = {e->IntAttribute("cx"), e->IntAttribute("cy")};
            Point radius = {e->IntAttribute("rx"), e->IntAttribute("ry")};
            elem = new Ellipse(fill, center, radius);
        }
        else if (tag == "rect")
        {
            Color fill   = parse_color(e->Attribute("fill"));
            Point corner = {e->IntAttribute("x"), e->IntAttribute("y")};
            int width    = e->IntAttribute("width");
            int height   = e->IntAttribute("height");
            elem = new Rect(corner, width, height, fill);
        }
        else if (tag == "line")
        {
            Color stroke = parse_color(e->Attribute("stroke"));
            Point start  = {e->IntAttribute("x1"), e->IntAttribute("y1")};
            Point end    = {e->IntAttribute("x2"), e->IntAttribute("y2")};
            elem = new Line(start, end, stroke);
        }
        else if (tag == "polyline")
        {
            Color stroke      = parse_color(e->Attribute("stroke"));
            vector<Point> pts = parse_points(e->Attribute("points"));
            elem = new Polyline(pts, stroke);
        }
        else if (tag == "polygon")
        {
            Color fill        = parse_color(e->Attribute("fill"));
            vector<Point> pts = parse_points(e->Attribute("points"));
            elem = new Polygon(pts, fill);
        }
        else if (tag == "g")
        {
            vector<SVGElement *> group_elems;
            XMLElement *child = e->FirstChildElement();
            while (child != nullptr)
            {
                SVGElement *child_elem = parse_element(child, id_map);
                if (child_elem != nullptr)
                {
                    apply_transform(child_elem, child->Attribute("transform"), child->Attribute("transform-origin"));
                    const char *id = child->Attribute("id");
                    if (id != nullptr)
                        id_map[id] = child_elem;
                    group_elems.push_back(child_elem);
                }
                child = child->NextSiblingElement();
            }
            elem = new Group(group_elems);
        }
        else if (tag == "use")
        {
            const char *href = e->Attribute("href");
            if (href != nullptr)
            {
                string id = string(href).substr(1); // tira o '#'
                if (id_map.count(id) > 0)
                    elem = id_map[id]->clone();
            }
        }

        if (elem != nullptr)
        {
            const char *id = e->Attribute("id");
            if (id != nullptr)
                id_map[id] = elem;
        }

        return elem;
    }



    void readSVG(const string &svg_file,
                 Point &dimensions,
                 vector<SVGElement *> &svg_elements)
    {
        XMLDocument doc;
        XMLError r = doc.LoadFile(svg_file.c_str());
        if (r != XML_SUCCESS)
        {
            throw runtime_error("Unable to load " + svg_file);
        }



        XMLElement *root = doc.RootElement();
        dimensions.x = root->IntAttribute("width");
        dimensions.y = root->IntAttribute("height");



        map<string, SVGElement *> id_map;



        XMLElement *e = root->FirstChildElement();
        while (e != nullptr)
        {
            SVGElement *elem = parse_element(e, id_map);



            if (elem != nullptr)
            {
                apply_transform(elem, e->Attribute("transform"), e->Attribute("transform-origin"));
                const char *id = e->Attribute("id");
                if (id != nullptr)
                    id_map[id] = elem;
                svg_elements.push_back(elem);
            }



            e = e->NextSiblingElement();
        }
    }
}