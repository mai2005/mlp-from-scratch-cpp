#ifndef DSAHEADER_H
#define DSAHEADER_H

#include "list/XArrayList.h"
#include "list/DLinkedList.h"
#include "hash/xMap.h"

template<class T>
using xvector = XArrayList<T>;
template<class T>
using xlist = DLinkedList<T>;
template<class K, class V>
using xmap = xMap<K, V>;


#endif /* DSAHEADER_H */

