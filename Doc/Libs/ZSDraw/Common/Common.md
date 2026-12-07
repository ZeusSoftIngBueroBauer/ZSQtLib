@page _PAGE_Libs_ZSDraw_Common Common

The `Common` module provides basic types, settings and helper classes used
throughout the whole ZSDraw library. None of the classes in this module
depend on the Qt Graphics View Framework classes of the `Drawing` module.

# Classes and their relationship

- `ZS::Draw::CDrawSettings` bundles the pen (line), fill (brush) and label
  settings used to render a graphical object. Instances of this class are
  stored by `CGraphObj` (module `Drawing/GraphObjs`) and are modified by the
  format widgets of the module `Widgets/GraphObjFormat`.
- `ZS::Draw::CDrawGridSettings` describes the settings of the background grid
  of a drawing scene (visibility, line style, grid width/height). It is used
  by `CDrawingScene` and `CDrawingView` (module `Drawing` and
  `Widgets/Drawing`).
- `ZS::Draw::CDrawingSize` describes the size (width, height, unit) of a
  drawing scene or of a graphical object.
- `ZS::Draw::CPhysValPoint`, `CPhysValLine`, `CPhysValRect`, `CPhysValPolygon`
  and `CPhysValShape` are physical value based counterparts of `QPointF`,
  `QLineF`, `QRectF` and `QPolygonF`. They store coordinates together with
  their physical unit (e.g. mm, px) and allow coordinates to be converted
  between units (see also library `ZSPhysVal`). These classes are used
  everywhere a geometry of a graphical object has to be described
  independently of a concrete unit.
- `ZS::Draw::CUnit` and the related enumeration `ZS::Draw::EUnit` (declared in
  `ZSDrawUnits.h`) define the physical units supported by the drawing (e.g.
  millimeters, pixels) and provide conversion factors between pixels and
  metric units depending on the screen resolution.
- `ZSDrawMsg.h` declares the custom `QEvent` derived message classes used to
  communicate state changes of graphical objects (e.g. geometry changes)
  between the model classes and the widgets observing them.
- `ZSDrawAux.h` provides free auxiliary functions used throughout the library,
  e.g. converting enumeration values to human readable strings for tracing
  purposes.
- `ZSDrawDllMain.h` defines the `ZSDRAWDLL_API` export/import macro used to
  build the ZSDraw library as a shared library (DLL) and declares the module's
  trace admin objects.

# Relationship to other modules

The classes of this module are used as value types (geometry, settings,
units) by the model classes of `Drawing/GraphObjs` and `Drawing/ObjFactories`
and are edited by the widgets of `Widgets/GraphObjFormat` and
`Widgets/GraphObjs`.
