@page _PAGE_Libs_ZSDraw_Drawing_ObjFactories Drawing/ObjFactories

This module implements the factory pattern used to create the graphical
objects of module `Drawing/GraphObjs`.

# Classes and their relationship

- `ZS::Draw::CObjFactory` – abstract base class for all object factories.
  Each factory is responsible for creating instances of exactly one graphical
  object type (e.g. a line, a rectangle). A factory is also derived from
  `ZS::System::CIdxTreeEntry` so that all registered factories can be
  organized in an index tree (grouped e.g. into "Standard Shapes" and
  "Connections", see `c_strGroupNameStandardShapes` and
  `c_strGroupNameConnections`) and shown in a tool box widget
  (see `Widgets/ObjFactories`).
- `ZS::Draw::CObjFactories` – static registry managing all available object
  factories. `CDrawingScene` (module `Drawing`) uses this registry to create
  new graphical objects by group name and type, and the tree model
  `ZSDrawGraphObjsTreeModel` (module `Widgets/TreeView`) uses it to look up
  the tool icon of a graphical object's factory.
- `ZS::Draw::CObjFactoryLine`, `CObjFactoryRect`, `CObjFactoryEllipse`,
  `CObjFactoryPolygon`, `CObjFactoryPolyline`, `CObjFactoryText`,
  `CObjFactoryPixmap`, `CObjFactoryGroup` – concrete factories creating the
  standard shapes of module `Drawing/GraphObjs`.
- `ZS::Draw::CObjFactoryConnectionPoint` and `CObjFactoryConnectionLine` –
  concrete factories creating connection points and connection lines.

# Relationship to other modules

`CDrawingScene` (module `Drawing`) uses `CObjFactories`/`CObjFactory` to
instantiate graphical objects (module `Drawing/GraphObjs`). The registry is
also used by the tool box model `CModelObjFactories` (module
`Widgets/ObjFactories`) to present the available object types to the user.
