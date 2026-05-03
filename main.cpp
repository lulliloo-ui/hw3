#include <iostream>

template< class T >
struct BiTree {
  T val;
  BiTree< T > *lt, *rt, *parent;
};

enum Dir {fall_left, parent};

template< class T >
std::pair< size_t, BiTree< T > *> parent(BiTree< T > *root)
{
  if (!root) {
    return {0, nullptr};
  }
  size_t path = 0;
  BiTree< T > * parent = root->parent;
  while (parent && parent->rt == root) {
    root = parent;
    parent = root->parent;
    path++;
  }
  return {path, parent};
}

template< class T >
std::pair< size_t, BiTree< T > *> fall_left(BiTree< T > *root)
{
  size_t path = 0;
  while (root->lt) {
    root = root->lt;
    path++;
  }
  return {path, root};
}

template< class T >
std::tuple< Dir, size_t, BiTree< T > *> nextStruct(BiTree< T > *root)
{
  if (root->lt) {
    auto result = fall_left(root->lt);
    return {Dir::fall_left, result.first, result.second};
  }
  auto result = parent(root);
  return {Dir::parent, result.first, result.second};
}

template< class T >
std::tuple< BiTree< T > *, BiTree< T > *, bool> isEqualStructStart(BiTree< T >* lhs_start, BiTree< T >* rhs_start)
{
  auto ln = nextStruct(lhs_start);
  auto rn = nextStruct(rhs_start);
  while (std::get< 0 >(ln) == std::get< 0 >(rn) &&
      std::get< 1 >(ln) == std::get< 1 >(rn) &&
      std::get< 2 >(ln) && std::get< 2 >(rn)) {
    ln = nextStruct(std::get< 2 >(ln));
    rn = nextStruct(std::get< 2 >(rn));
  }
  bool dir = std::get< 0 >(ln) == std::get< 0 >(rn);
  return {std::get< 2 >(ln), std::get< 2 >(rn), dir};
}

template< class T > struct InclusionIt {
  std::pair< BiTree< T > *, BiTree< T > * > incl;
};
template< class T >
InclusionIt< T > begin(BiTree< T > * lhs, BiTree< T > * pattern)
{
  auto ln = fall_left(lhs).second;
  auto patt_start = fall_left(pattern).second;
  while (ln) {
    auto includ = isEqualStructStart(ln, patt_start);
    if (!std::get< 1 >(includ) && std::get< 2 >(includ)) {
      return {{ln, std::get< 0 >(includ)}};
    }
    ln = std::get< 2 >(nextStruct(ln));
  }
  return {{nullptr, nullptr}};
}

template< class T >
InclusionIt< T > next(InclusionIt< T > curr, BiTree< T > * pattern)
{
  auto start_from = curr.incl.second;
  auto patt_start = fall_left(pattern).second;
  while (start_from) {
    auto includ = isEqualStructStart(start_from, patt_start);
    if (!std::get< 1 >(includ) && std::get<2>(includ)) {
      return {{start_from, std::get<0>(includ)}};
    }
    start_from = std::get< 2 >(nextStruct(start_from));
  }
  return {{nullptr, nullptr}};
}

template< class T >
bool hasNext(InclusionIt<T> curr, BiTree< T >* pattern)
{
  auto next_it = next(curr, pattern);
  return next_it.incl.first != nullptr;
}




int main()
{}