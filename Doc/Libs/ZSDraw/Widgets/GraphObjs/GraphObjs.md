@page _PAGE_Libs_ZSDraw_Widgets_GraphObjs Widgets/GraphObjs

This module provides, for each concrete graphical object type of module
`Drawing/GraphObjs`, a matching properties dialog, properties widget and – for
geometry related properties – a Qt item model and table view. These widgets
allow the geometry and other properties of a single graphical object to be
inspected and edited in detail (as opposed to the format widgets of module
`Widgets/GraphObjFormat` which operate on potentially multiple selected
objects at once).

# Classes and their relationship

For most graphical object types (`CGraphObjLine`, `CGraphObjRect`,
`CGraphObjEllipse`, `CGraphObjPolygon`, `CGraphObjText`,
`CGraphObjConnectionLine`, `CGraphObjConnectionPoint`, `CGraphObjGroup`) the
module follows the same pattern:

- `CGraphObj<Type>PropertiesDlg` – dialog hosting the properties widget.
- `CGraphObj<Type>PropertiesWdgt` – widget showing general and geometry
  specific properties; derived from the common base
  `ZS::Draw::CWdgtGraphObjPropertiesAbstract`.
- `CGraphObj<Type>GeometryModel` – Qt item model
  (`QAbstractTableModel`/`QAbstractItemModel`) exposing the geometry values
  (points, coordinates) of the graphical object for use in a table view.
- `CGraphObj<Type>GeometryPropertiesWdgt` – widget combining the geometry
  model with input fields/table view.
- `CGraphObjPolygonGeometryTableView` / `CGraphObjConnectionLineGeometryTableView`
  – specialized table views presenting the geometry models of polygons and
  connection lines (list of points respectively list of connected segments).

Additional classes:

- `ZS::Draw::CWdgtGraphObjPropertiesAbstract` – common abstract base class
  for all `CGraphObj<Type>PropertiesWdgt` classes, providing shared
  functionality (e.g. name, draw settings).
- `ZS::Draw::CWdgtStackGraphObjsProperties` – stacked widget that shows the
  properties widget matching the type of the currently selected graphical
  object.
- `ZS::Draw::CModelGraphObjLabels` / `CWdgtPropertiesGraphObjLabels` – model
  and widget listing the labels (module `Drawing/GraphObjs`,
  `CGraphObjLabel`) attached to a graphical object.
- `ZS::Draw::CModelGraphObjPaintOptions` / `CWdgtPropertiesGraphObjPaintOptions`
  – model and widget for paint related options (e.g. z-order, visibility).
- `ZS::Draw::CWdgtPropertiesGraphObjLineStyle`, `CWdgtPropertiesGraphObjFillStyle`,
  `CWdgtPropertiesGraphObjTextStyle`, `CWdgtPropertiesGraphObjGridStyle` –
  reusable sub widgets to edit pen, brush, text and grid style, shared by
  several of the `CGraphObj<Type>PropertiesWdgt` classes above.
- `ZS::Draw::CDlgEditGraphObjLineGeometryProperty` – small dialog to edit a
  single geometry value (point) of a line or polyline.

# Relationship to other modules

These widgets display and edit the properties of a specific instance of
`CGraphObj` (module `Drawing/GraphObjs`). They are typically opened via the
drawing view's (module `Widgets/Drawing`) or tree view's (module
`Widgets/TreeView`) context menu and use the pen/brush/text-style sub widgets
also shared with module `Widgets/GraphObjFormat`.
