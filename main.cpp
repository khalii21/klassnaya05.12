#include <iostream>

namespace topit
{
  struct p_t
  {
    int x, y;
  };
  bool operator==(p_t, p_t);
  bool operator!=(p_t, p_t);
  struct f_t
  {
    p_t aa, bb;
  };
  struct IDraw
  {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t) const = 0;
    virtual ~IDraw() = default;
  };
  struct Dot : IDraw
  {
    Dot(int x, int y);
    explicit Dot(p_t dd);
    p_t begin() const override;
    p_t next(p_t) const override;
    p_t d;
  };
  struct Vertical : IDraw
  {
    Verical(int x, int y1, int y2)
    Vertical(p_t start)
    p_t begin() const override;
    p_t next(p_t) const override;
    p_t sp;
    p_t ep;
    int lng;
  };
}

topit::Vertical::Vertical(p_t start, int lng):
  IDraw(),
  sp(start),
  lng(lng)
{}

topit::Vertical::Vertical(int x, int y1, int y2):
  IDraw(),
  if y1 < y2
  {
    sp{x,y1},
    ep{x,y2},
    lng(y2 - y1 + 1)
  }
  else
  {
    sp{x,y2},
    ep{x,y1},
    lng(y1 - y2 + 1)
  }
{}

topit::Vertical::Vertical::begin() const
{
  return sp;
}

topit::Vertical::Vertical::next(p_t prev) const
{
  size_t i = 1;
  if (i < lng)
  {
    p_t np = {sp.x, sp.y + i}
    i++
    return np;
  }
  return prev;
}



bool topit::operator==(p_t a, p_t b)
{
  return ((a.x == b.x) && (a.y == b.y));
}

bool topit::operator!=(p_t a, p_t b)
{
  return !(a == b);
}

topit::Dot::Dot(p_t dd):
  IDraw(),
  d{dd}
{}

topit::Dot::Dot(int x, int y):
  IDraw(),
  d{x, y}
{}

topit::p_t topit::Dot::begin() const
{
  return d;
}

topit::p_t topit::Dot::next(p_t prev) const
{
  if (prev != begin())
  {
    throw std::logic_error("bad input");
  }
  return d;
}


// должен расширять заданный массив точками из очередной фигуры
size_t points(const IDraw & d, p_t ** pts, size_t & s);
// найти минимум и максимум по каждой координате и сформировать фрейм
f_t frame(const p_t * pts, size_t s);
// построить полотно
char * canvas(f_t fr, const char * fill);
// координаты точки перевести в координаты в массиве
void paint(char * cnv, f_t fr, p_t p, const chat * fill);
// вывод двумерного массива на основе размеров определяемых фреймом
void flush(std::ostream & os, const char * cnv, f_t fr);

int main()
{
  using topit::p_t;
  using topit::f_t;
  using topit::IDraw;
  using topit::Dot;
  size_t lng_shps = 3;
  IDraw * shps[lng_shps] = {};
  for (size_t i = 0; i < lng_shps; i++)
  {
    shps[i] = nullptr;
  }
  int err = 0;
  try
  {
    shps[0] = new Dot(0, 0);
    shps[1] = new Dot(5, 2);
    shps[2] = new Dot(1, 6);
    shps[3] = new Vertical(2, 3, 9);
    for (size_t i = 0; i < lng_shps; i++)
    {
      s += points(*(shps[i]), & pts, s);
    }
    f_t fr = frame(pts, s);
    char * cnv = canvas(fr, ".");
    for (size_t i = 0; i < s; i++)
    {
      paint(cnv, fr, pts[i], "#");
    }
    flush(std::cout, cnv, fr);
  }
  catch (...)
  {
    err = 2;
    std::cerr << "Bad drawing" << '\n';
  }
  delete[] pts;
  for (size_t i = 0; i < lng_shps; ++i)
  {
    delete[] shps[i];
  }
  p_t a{1, 0}, b{1, 0};
  topit::IDraw * p = new topit::Dot(10, 10);
  std::cout << (a == b) << '\n';
  return err;
}

