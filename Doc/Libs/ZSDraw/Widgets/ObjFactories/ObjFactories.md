@page _PAGE_Libs_ZSDraw_Widgets_ObjFactories Widgets/ObjFactories

This module provides the Qt item model used to present the registered object
factories (module `Drawing/ObjFactories`) in a tool box widget, e.g. the tool
box of `ZS::Draw::CDrawingWidget` (module `Widgets/Drawing`).

# Classes and their relationship

- `ZS::Draw::CModelObjFactories` – item model exposing the index tree of
  registered object factories (`ZS::Draw::CObjFactories`, module
  `Drawing/ObjFactories`) to a Qt view (e.g. a tree or list view), including
  each factory's tool icon and group. Selecting an entry in the associated
  view allows the user to choose which type of graphical object to draw next.

# Relationship to other modules

`CModelObjFactories` is used by the tool box of `CDrawingWidget` (module
`Widgets/Drawing`) to let the user select the object factory
(module `Drawing/ObjFactories`) used to create new graphical objects
(module `Drawing/GraphObjs`) in the drawing scene (module `Drawing`).
