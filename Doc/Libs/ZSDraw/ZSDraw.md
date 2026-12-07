@page _PAGE_Libs_ZSDraw Library ZSDraw

ZSDraw is a library providing classes to create, edit, display and persist two
dimensional vector drawings based on the Qt Graphics View Framework
(`QGraphicsScene`, `QGraphicsView`, `QGraphicsItem`).

The library is organized into the following logical sub modules:

- @subpage _PAGE_Libs_ZSDraw_Common
- @subpage _PAGE_Libs_ZSDraw_Drawing
- @subpage _PAGE_Libs_ZSDraw_Widgets

# Overview

The central class of the library is `ZS::Draw::CDrawingScene` which is derived
from `QGraphicsScene` and manages the graphical objects (`ZS::Draw::CGraphObj`
and its subclasses) of a drawing. Graphical objects are created using object
factories (`ZS::Draw::CObjFactory` and its subclasses) which are registered at
a central registry (`ZS::Draw::CObjFactories`). Besides the model classes under
`Drawing`, the library provides ready to use Qt widgets under `Widgets` to
display and edit the drawing scene, to format graphical objects and to show
the graphical objects within a tree view.
