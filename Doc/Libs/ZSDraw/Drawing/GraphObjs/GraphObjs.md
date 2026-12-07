@page _PAGE_Libs_ZSDraw_Drawing_GraphObjs Drawing/GraphObjs

This module contains the classes representing the graphical objects that can
be part of a drawing (`ZS::Draw::CDrawingScene`, module `Drawing`).

# Class hierarchy

`ZS::Draw::CGraphObj` is the abstract base class for all graphical objects.
It is derived from `ZS::System::CIdxTreeEntry` (and not from `QGraphicsItem`,
to avoid diamond/double inheritance problems) so that every graphical object
can be added to the index tree of graphical objects managed by
`CDrawingScene` and can therefore be shown and accessed through a tree view
(module `Widgets/TreeView`). Concrete graphical object classes are derived
both from `CGraphObj` and from the matching `QGraphicsItem` subclass, e.g.:

# Classes and their relationship

- `ZS::Draw::CGraphObj` – abstract base class. Stores the draw settings
  (`CDrawSettings`, module `Common`), the geometry (in physical values, see
  `CPhysValPoint`/`CPhysValRect` etc. in module `Common`) and manages the
  object's labels and selection points.
- `ZS::Draw::CGraphObjLine`, `CGraphObjRect`, `CGraphObjEllipse`,
  `CGraphObjPolygon`, `CGraphObjText`, `CGraphObjPixmap` – concrete shapes,
  each combining `CGraphObj` with the corresponding `QGraphicsItem` subclass
  (`QGraphicsLineItem`, `QGraphicsRectItem`, `QGraphicsEllipseItem`,
  `QGraphicsPolygonItem`, `QGraphicsTextItem`/`CGraphicsTextItem`,
  `QGraphicsPixmapItem`).
- `ZS::Draw::CGraphObjGroup` – a graphical object that itself can contain
  other graphical objects (composite pattern), enabling grouping and
  ungrouping of objects.
- `ZS::Draw::CGraphObjConnectionPoint` and `CGraphObjConnectionLine` –
  represent connection points of a graphical object and lines connecting two
  connection points, used to build diagrams where shapes are linked together.
- `ZS::Draw::CGraphObjSelectionPoint` – represents one of the small handles
  shown around a selected graphical object, used to resize or reshape it.
- `ZS::Draw::CGraphObjLabel` – a text label attached to a graphical object
  (e.g. showing its name or a geometry value).
- `ZS::Draw::CGraphObjLabelGeometryPosition`, `CGraphObjLabelGeometryWidth`,
  `CGraphObjLabelGeometryHeight`, `CGraphObjLabelGeometryLength`,
  `CGraphObjLabelGeometryAngle`, `CGraphObjLabelGeometryDX`,
  `CGraphObjLabelGeometryDY` – specialized labels that automatically display
  and track a geometry property (position, width, height, length, angle,
  horizontal/vertical distance) of the graphical object they belong to.
- `ZS::Draw::CGraphicsTextItem` – helper `QGraphicsTextItem` derived class
  used internally by `CGraphObjText` and labels to edit text in place.

# Relationship to other modules

Instances of these classes are created by the matching factories of module
`Drawing/ObjFactories` and are managed by `CDrawingScene` (module `Drawing`).
Their properties are displayed and edited through the widgets of module
`Widgets/GraphObjs` and formatted through the widgets of module
`Widgets/GraphObjFormat`.
