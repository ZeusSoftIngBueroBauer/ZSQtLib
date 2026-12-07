@page _PAGE_Libs_ZSDraw_Widgets_Drawing Widgets/Drawing

This module provides the central widgets used to display and edit a drawing
scene (`ZS::Draw::CDrawingScene`, module `Drawing`).

# Classes and their relationship

- `ZS::Draw::CDrawingView` – derived from `QGraphicsView`, renders the
  drawing scene, handles mouse and keyboard interaction (e.g. drawing new
  objects, selecting, moving, rotating, mirroring objects) and shows the grid
  using `ZS::Draw::CGridLabels`.
- `ZS::Draw::CGridLabels` – draws the coordinate/grid labels along the
  borders of the drawing view.
- `ZS::Draw::CDrawingWidget` – a composite widget combining the
  `CDrawingView` with a tool box (listing object factories, see module
  `Widgets/ObjFactories`) and other auxiliary widgets, forming the central
  widget of a drawing application (e.g. the ZSDraw product application).
- `ZS::Draw::CDlgDrawingViewProperties` / `CWdgtDrawingViewProperties` –
  dialog and widget used to edit the properties of the drawing view (e.g.
  size, unit, zoom).
- `ZS::Draw::CDlgDrawingViewDrawSettings` / `CWdgtDrawingViewDrawSettings` –
  dialog and widget used to edit the default draw settings
  (`CDrawSettings`, module `Common`) applied to newly created graphical
  objects.

# Relationship to other modules

`CDrawingView` renders the `CDrawingScene` (module `Drawing`) which contains
the graphical objects of module `Drawing/GraphObjs`. `CDrawingWidget`
integrates the tool box backed by `Widgets/ObjFactories` and typically is
used alongside the tree view of module `Widgets/TreeView` and the properties
widgets of module `Widgets/GraphObjs`.
