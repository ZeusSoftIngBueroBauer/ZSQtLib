@page _PAGE_Libs_ZSDraw_Widgets_TreeView Widgets/TreeView

This module provides a hierarchical, tree based view of the graphical objects
contained in a drawing scene (`ZS::Draw::CDrawingScene`, module `Drawing`), as
an alternative to the graphical representation shown by `Widgets/Drawing`.

# Classes and their relationship

- `ZS::Draw::CModelIdxTreeGraphObjs` – Qt item model derived from
  `ZS::System::GUI::CModelIdxTree`, wrapping the index tree of graphical
  objects (`CGraphObj` and subclasses, module `Drawing/GraphObjs`) managed by
  a `CDrawingScene`. Provides names and icons (root, branch, leave, label and
  selection point icons as well as the object factory's tool icon, module
  `Drawing/ObjFactories`) for display in a tree view.
- `ZS::Draw::CGraphObjsTreeView` – derived from
  `ZS::System::GUI::CIdxTreeView` (a `QTreeView` specialization), presents the
  `CModelIdxTreeGraphObjs` model and adds drawing specific context menu
  actions (e.g. show/hide, rename, delete, group/ungroup).
- `ZS::Draw::CWdgtGraphObjsTree` – composite widget combining the
  `CGraphObjsTreeView` with toolbar actions for convenient use within a
  drawing application.
- `ZS::Draw::CWdgtGraphObjs` – top level widget combining the graphical
  objects tree widget with further controls, typically embedded as a dock
  widget beside the drawing view (module `Widgets/Drawing`).

# Relationship to other modules

`CModelIdxTreeGraphObjs` directly wraps the index tree owned by
`CDrawingScene` (module `Drawing`), so selecting or modifying entries in the
tree view is reflected in the drawing view (module `Widgets/Drawing`) and
vice versa. Icons shown for graphical object entries are obtained from the
matching object factory (module `Drawing/ObjFactories`).
