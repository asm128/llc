#include "llc_gui.h"
#include "llc_test_core.h"

GDEFINE_ENUM_TYPE(CONTROL_TABLE_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, EMPTY              ,  0, "A new control table must have no indexed or queued state.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, CREATE_INDEX       ,  1, "Sequential control creation must return the matching table index.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, PARALLEL_COUNT     ,  2, "Control creation must keep every indexed table array synchronized.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, STATE_DEFAULT      ,  3, "A created control must initialize state and parent identity.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, TEXT_STATE_DEFAULT ,  4, "A created control must initialize empty per-character state.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, PLACEMENT_DEFAULT  ,  5, "A created control must initialize placement defaults.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, AREA_DEFAULT       ,  6, "A created control must initialize empty calculated areas.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, CONSTRAINT_DEFAULT ,  7, "A created control must initialize constraint defaults.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, DRAW_DEFAULT       ,  8, "A created control must initialize drawing state and the supplied palettes.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, TEXT_DEFAULT       ,  9, "A created control must initialize text defaults.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, IMAGE_DEFAULT      , 10, "A created control must initialize empty image state.");
GDEFINE_ENUM_VALUED(CONTROL_TABLE_TEST_RESULT, CHILDREN_DEFAULT   , 11, "A created control must initialize an empty child list.");

::llc::err_t test_control_table(::llc::ATestError & errors, [[maybe_unused]] ::llc::vcst_t outputFolder) {
	::llc::SControlTable controls = {};
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.States.size()     , "States count:%u, expected:0."     , controls.States.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.TextState.size()  , "TextState count:%u, expected:0."  , controls.TextState.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.Placement.size()  , "Placement count:%u, expected:0."  , controls.Placement.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.Area.size()       , "Area count:%u, expected:0."       , controls.Area.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.Constraints.size(), "Constraints count:%u, expected:0.", controls.Constraints.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.Draw.size()       , "Draw count:%u, expected:0."       , controls.Draw.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.Text.size()       , "Text count:%u, expected:0."       , controls.Text.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.Images.size()     , "Images count:%u, expected:0."     , controls.Images.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.Children.size()   , "Children count:%u, expected:0."   , controls.Children.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_EMPTY, controls.EventQueue.size() , "EventQueue count:%u, expected:0." , controls.EventQueue.size());

	::llc::asts1_t<::llc::GUI_CONTROL_PALETTE_COUNT> defaultColors = {9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
	cnst ::llc::cid_t first = ::llc::controlCreate(controls, defaultColors);
	LLC_TEST_REQUIREF(errors, CONTROL_TABLE_TEST_RESULT_CREATE_INDEX, first != 0, "First index:%i expected:0.", first);

	cnst ::llc::SControlPlacement placementDefault = {};
	cnst ::llc::SControlArea areaDefault = {};
	cnst ::llc::SControlConstraints constraintDefault = {};
	cnst ::llc::SControlText textDefault = {};
	cnst ::llc::SControlImage imageDefault = {};
	cnst ::llc::SControlState & state = controls.States[first];
	cnst ::llc::SControlPlacement & placement = controls.Placement[first];
	cnst ::llc::SControlArea & area = controls.Area[first];
	cnst ::llc::SControlConstraints & constraints = controls.Constraints[first];
	cnst ::llc::SControlDraw & draw = controls.Draw[first];
	cnst ::llc::SControlText & text = controls.Text[first];
	cnst ::llc::SControlImage & image = controls.Images[first];
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_STATE_DEFAULT, state.Parent != ::llc::CID_INVALID, "State.Parent:%i, expected:%i.", state.Parent, ::llc::CID_INVALID);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_STATE_DEFAULT, state.Flag != 0, "State.Flag:%u, expected:0.", (::llc::u2_t)state.Flag);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_STATE_DEFAULT, state.Mask != ::llc::GUI_CONTROL_FLAG_All, "State.Mask:%u, expected:%u.", (::llc::u2_t)state.Mask, (::llc::u2_t)::llc::GUI_CONTROL_FLAG_All);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_TEXT_STATE_DEFAULT, controls.TextState[first].size(), "TextState[%i] count:%u, expected:0.", first, controls.TextState[first].size());

	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PLACEMENT_DEFAULT, placement.Area != placementDefault.Area
		, "Placement.Area offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, placement.Area.Offset.x, placement.Area.Offset.y, placement.Area.Size.x, placement.Area.Size.y
		, placementDefault.Area.Offset.x, placementDefault.Area.Offset.y, placementDefault.Area.Size.x, placementDefault.Area.Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PLACEMENT_DEFAULT, placement.Margin != placementDefault.Margin
		, "Placement.Margin:{%i,%i,%i,%i}, expected:{%i,%i,%i,%i}."
		, placement.Margin.Left, placement.Margin.Top, placement.Margin.Right, placement.Margin.Bottom
		, placementDefault.Margin.Left, placementDefault.Margin.Top, placementDefault.Margin.Right, placementDefault.Margin.Bottom);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PLACEMENT_DEFAULT, placement.Border != placementDefault.Border
		, "Placement.Border:{%i,%i,%i,%i}, expected:{%i,%i,%i,%i}."
		, placement.Border.Left, placement.Border.Top, placement.Border.Right, placement.Border.Bottom
		, placementDefault.Border.Left, placementDefault.Border.Top, placementDefault.Border.Right, placementDefault.Border.Bottom);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PLACEMENT_DEFAULT, placement.Align != placementDefault.Align, "Placement.Align:%i, expected:%i.", (int)placement.Align, (int)placementDefault.Align);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PLACEMENT_DEFAULT, placement.RelativeBorderSize != placementDefault.RelativeBorderSize, "Placement.RelativeBorderSize:%u, expected:%u.", (::llc::u2_t)placement.RelativeBorderSize, (::llc::u2_t)placementDefault.RelativeBorderSize);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PLACEMENT_DEFAULT, placement.RelativeMarginSize != placementDefault.RelativeMarginSize, "Placement.RelativeMarginSize:%u, expected:%u.", (::llc::u2_t)placement.RelativeMarginSize, (::llc::u2_t)placementDefault.RelativeMarginSize);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PLACEMENT_DEFAULT, placement.RelativeMetrics != placementDefault.RelativeMetrics, "Placement.RelativeMetrics:%u, expected:%u.", (::llc::u2_t)placement.RelativeMetrics, (::llc::u2_t)placementDefault.RelativeMetrics);

	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Total.Local != areaDefault.Total.Local
		, "Area.Total.Local offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, area.Total.Local.Offset.x, area.Total.Local.Offset.y, area.Total.Local.Size.x, area.Total.Local.Size.y
		, areaDefault.Total.Local.Offset.x, areaDefault.Total.Local.Offset.y, areaDefault.Total.Local.Size.x, areaDefault.Total.Local.Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Total.Global != areaDefault.Total.Global
		, "Area.Total.Global offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, area.Total.Global.Offset.x, area.Total.Global.Offset.y, area.Total.Global.Size.x, area.Total.Global.Size.y
		, areaDefault.Total.Global.Offset.x, areaDefault.Total.Global.Offset.y, areaDefault.Total.Global.Size.x, areaDefault.Total.Global.Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Client.Local != areaDefault.Client.Local
		, "Area.Client.Local offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, area.Client.Local.Offset.x, area.Client.Local.Offset.y, area.Client.Local.Size.x, area.Client.Local.Size.y
		, areaDefault.Client.Local.Offset.x, areaDefault.Client.Local.Offset.y, areaDefault.Client.Local.Size.x, areaDefault.Client.Local.Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Client.Global != areaDefault.Client.Global
		, "Area.Client.Global offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, area.Client.Global.Offset.x, area.Client.Global.Offset.y, area.Client.Global.Size.x, area.Client.Global.Size.y
		, areaDefault.Client.Global.Offset.x, areaDefault.Client.Global.Offset.y, areaDefault.Client.Global.Size.x, areaDefault.Client.Global.Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Text != areaDefault.Text
		, "Area.Text offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, area.Text.Offset.x, area.Text.Offset.y, area.Text.Size.x, area.Text.Size.y
		, areaDefault.Text.Offset.x, areaDefault.Text.Offset.y, areaDefault.Text.Size.x, areaDefault.Text.Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Rectangles[0] != areaDefault.Rectangles[0]
		, "Area.Rectangles[0] offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, area.Rectangles[0].Offset.x, area.Rectangles[0].Offset.y, area.Rectangles[0].Size.x, area.Rectangles[0].Size.y
		, areaDefault.Rectangles[0].Offset.x, areaDefault.Rectangles[0].Offset.y, areaDefault.Rectangles[0].Size.x, areaDefault.Rectangles[0].Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Rectangles[1] != areaDefault.Rectangles[1]
		, "Area.Rectangles[1] offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, area.Rectangles[1].Offset.x, area.Rectangles[1].Offset.y, area.Rectangles[1].Size.x, area.Rectangles[1].Size.y
		, areaDefault.Rectangles[1].Offset.x, areaDefault.Rectangles[1].Offset.y, areaDefault.Rectangles[1].Size.x, areaDefault.Rectangles[1].Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Rectangles[2] != areaDefault.Rectangles[2]
		, "Area.Rectangles[2] offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, area.Rectangles[2].Offset.x, area.Rectangles[2].Offset.y, area.Rectangles[2].Size.x, area.Rectangles[2].Size.y
		, areaDefault.Rectangles[2].Offset.x, areaDefault.Rectangles[2].Offset.y, areaDefault.Rectangles[2].Size.x, areaDefault.Rectangles[2].Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Rectangles[3] != areaDefault.Rectangles[3]
		, "Area.Rectangles[3] offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, area.Rectangles[3].Offset.x, area.Rectangles[3].Offset.y, area.Rectangles[3].Size.x, area.Rectangles[3].Size.y
		, areaDefault.Rectangles[3].Offset.x, areaDefault.Rectangles[3].Offset.y, areaDefault.Rectangles[3].Size.x, areaDefault.Rectangles[3].Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Rectangles[4] != areaDefault.Rectangles[4]
		, "Area.Rectangles[4] offset:{%i,%i} size:{%i,%i}, expected offset:{%i,%i} size:{%i,%i}."
		, area.Rectangles[4].Offset.x, area.Rectangles[4].Offset.y, area.Rectangles[4].Size.x, area.Rectangles[4].Size.y
		, areaDefault.Rectangles[4].Offset.x, areaDefault.Rectangles[4].Offset.y, areaDefault.Rectangles[4].Size.x, areaDefault.Rectangles[4].Size.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Triangles[0] != areaDefault.Triangles[0], "Area.Triangles[0]:{{%i,%i},{%i,%i},{%i,%i}}, expected:{{%i,%i},{%i,%i},{%i,%i}}.", area.Triangles[0].A.x, area.Triangles[0].A.y, area.Triangles[0].B.x, area.Triangles[0].B.y, area.Triangles[0].C.x, area.Triangles[0].C.y, areaDefault.Triangles[0].A.x, areaDefault.Triangles[0].A.y, areaDefault.Triangles[0].B.x, areaDefault.Triangles[0].B.y, areaDefault.Triangles[0].C.x, areaDefault.Triangles[0].C.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Triangles[1] != areaDefault.Triangles[1], "Area.Triangles[1]:{{%i,%i},{%i,%i},{%i,%i}}, expected:{{%i,%i},{%i,%i},{%i,%i}}.", area.Triangles[1].A.x, area.Triangles[1].A.y, area.Triangles[1].B.x, area.Triangles[1].B.y, area.Triangles[1].C.x, area.Triangles[1].C.y, areaDefault.Triangles[1].A.x, areaDefault.Triangles[1].A.y, areaDefault.Triangles[1].B.x, areaDefault.Triangles[1].B.y, areaDefault.Triangles[1].C.x, areaDefault.Triangles[1].C.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Triangles[2] != areaDefault.Triangles[2], "Area.Triangles[2]:{{%i,%i},{%i,%i},{%i,%i}}, expected:{{%i,%i},{%i,%i},{%i,%i}}.", area.Triangles[2].A.x, area.Triangles[2].A.y, area.Triangles[2].B.x, area.Triangles[2].B.y, area.Triangles[2].C.x, area.Triangles[2].C.y, areaDefault.Triangles[2].A.x, areaDefault.Triangles[2].A.y, areaDefault.Triangles[2].B.x, areaDefault.Triangles[2].B.y, areaDefault.Triangles[2].C.x, areaDefault.Triangles[2].C.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Triangles[3] != areaDefault.Triangles[3], "Area.Triangles[3]:{{%i,%i},{%i,%i},{%i,%i}}, expected:{{%i,%i},{%i,%i},{%i,%i}}.", area.Triangles[3].A.x, area.Triangles[3].A.y, area.Triangles[3].B.x, area.Triangles[3].B.y, area.Triangles[3].C.x, area.Triangles[3].C.y, areaDefault.Triangles[3].A.x, areaDefault.Triangles[3].A.y, areaDefault.Triangles[3].B.x, areaDefault.Triangles[3].B.y, areaDefault.Triangles[3].C.x, areaDefault.Triangles[3].C.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Triangles[4] != areaDefault.Triangles[4], "Area.Triangles[4]:{{%i,%i},{%i,%i},{%i,%i}}, expected:{{%i,%i},{%i,%i},{%i,%i}}.", area.Triangles[4].A.x, area.Triangles[4].A.y, area.Triangles[4].B.x, area.Triangles[4].B.y, area.Triangles[4].C.x, area.Triangles[4].C.y, areaDefault.Triangles[4].A.x, areaDefault.Triangles[4].A.y, areaDefault.Triangles[4].B.x, areaDefault.Triangles[4].B.y, areaDefault.Triangles[4].C.x, areaDefault.Triangles[4].C.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Triangles[5] != areaDefault.Triangles[5], "Area.Triangles[5]:{{%i,%i},{%i,%i},{%i,%i}}, expected:{{%i,%i},{%i,%i},{%i,%i}}.", area.Triangles[5].A.x, area.Triangles[5].A.y, area.Triangles[5].B.x, area.Triangles[5].B.y, area.Triangles[5].C.x, area.Triangles[5].C.y, areaDefault.Triangles[5].A.x, areaDefault.Triangles[5].A.y, areaDefault.Triangles[5].B.x, areaDefault.Triangles[5].B.y, areaDefault.Triangles[5].C.x, areaDefault.Triangles[5].C.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Triangles[6] != areaDefault.Triangles[6], "Area.Triangles[6]:{{%i,%i},{%i,%i},{%i,%i}}, expected:{{%i,%i},{%i,%i},{%i,%i}}.", area.Triangles[6].A.x, area.Triangles[6].A.y, area.Triangles[6].B.x, area.Triangles[6].B.y, area.Triangles[6].C.x, area.Triangles[6].C.y, areaDefault.Triangles[6].A.x, areaDefault.Triangles[6].A.y, areaDefault.Triangles[6].B.x, areaDefault.Triangles[6].B.y, areaDefault.Triangles[6].C.x, areaDefault.Triangles[6].C.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT, area.Triangles[7] != areaDefault.Triangles[7], "Area.Triangles[7]:{{%i,%i},{%i,%i},{%i,%i}}, expected:{{%i,%i},{%i,%i},{%i,%i}}.", area.Triangles[7].A.x, area.Triangles[7].A.y, area.Triangles[7].B.x, area.Triangles[7].B.y, area.Triangles[7].C.x, area.Triangles[7].C.y, areaDefault.Triangles[7].A.x, areaDefault.Triangles[7].A.y, areaDefault.Triangles[7].B.x, areaDefault.Triangles[7].B.y, areaDefault.Triangles[7].C.x, areaDefault.Triangles[7].C.y);

	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_CONSTRAINT_DEFAULT, constraints.AttachSizeToControl != constraintDefault.AttachSizeToControl, "Constraints.AttachSizeToControl:{%i,%i}, expected:{%i,%i}.", constraints.AttachSizeToControl.x, constraints.AttachSizeToControl.y, constraintDefault.AttachSizeToControl.x, constraintDefault.AttachSizeToControl.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_CONSTRAINT_DEFAULT, constraints.AttachSizeToText != constraintDefault.AttachSizeToText, "Constraints.AttachSizeToText:{%u,%u}, expected:{%u,%u}.", (::llc::u2_t)constraints.AttachSizeToText.x, (::llc::u2_t)constraints.AttachSizeToText.y, (::llc::u2_t)constraintDefault.AttachSizeToText.x, (::llc::u2_t)constraintDefault.AttachSizeToText.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_CONSTRAINT_DEFAULT, constraints.DockToControl != constraintDefault.DockToControl, "Constraints.DockToControl:{%i,%i,%i,%i}, expected:{%i,%i,%i,%i}.", constraints.DockToControl.Left, constraints.DockToControl.Top, constraints.DockToControl.Right, constraints.DockToControl.Bottom, constraintDefault.DockToControl.Left, constraintDefault.DockToControl.Top, constraintDefault.DockToControl.Right, constraintDefault.DockToControl.Bottom);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_CONSTRAINT_DEFAULT, constraints.SizeMinMax != constraintDefault.SizeMinMax, "Constraints.SizeMinMax min:{%i,%i} max:{%i,%i}, expected min:{%i,%i} max:{%i,%i}.", constraints.SizeMinMax.Min.x, constraints.SizeMinMax.Min.y, constraints.SizeMinMax.Max.x, constraints.SizeMinMax.Max.y, constraintDefault.SizeMinMax.Min.x, constraintDefault.SizeMinMax.Min.y, constraintDefault.SizeMinMax.Max.x, constraintDefault.SizeMinMax.Max.y);

	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, draw.ColorMode, "Draw.ColorMode:%u, expected:0.", (::llc::u2_t)draw.ColorMode);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, draw.FrameOut, "Draw.FrameOut:%u, expected:0.", (::llc::u2_t)draw.FrameOut);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, draw.NoBorder, "Draw.NoBorder:%u, expected:0.", (::llc::u2_t)draw.NoBorder);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, draw.NoClient, "Draw.NoClient:%u, expected:0.", (::llc::u2_t)draw.NoClient);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, draw.UseNewPalettes, "Draw.UseNewPalettes:%u, expected:0.", (::llc::u2_t)draw.UseNewPalettes);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, draw.ColorTheme, "Draw.ColorTheme:%i, expected:0.", draw.ColorTheme);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, draw.Palettes[0] != defaultColors[0], "Draw.Palettes[0]:%i, expected:%i.", draw.Palettes[0], defaultColors[0]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, draw.Palettes[1] != defaultColors[1], "Draw.Palettes[1]:%i, expected:%i.", draw.Palettes[1], defaultColors[1]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, draw.Palettes[2] != defaultColors[2], "Draw.Palettes[2]:%i, expected:%i.", draw.Palettes[2], defaultColors[2]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, draw.Palettes[3] != defaultColors[3], "Draw.Palettes[3]:%i, expected:%i.", draw.Palettes[3], defaultColors[3]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, draw.Palettes[4] != defaultColors[4], "Draw.Palettes[4]:%i, expected:%i.", draw.Palettes[4], defaultColors[4]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, draw.Palettes[5] != defaultColors[5], "Draw.Palettes[5]:%i, expected:%i.", draw.Palettes[5], defaultColors[5]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, draw.Palettes[6] != defaultColors[6], "Draw.Palettes[6]:%i, expected:%i.", draw.Palettes[6], defaultColors[6]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, draw.Palettes[7] != defaultColors[7], "Draw.Palettes[7]:%i, expected:%i.", draw.Palettes[7], defaultColors[7]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, draw.Palettes[8] != defaultColors[8], "Draw.Palettes[8]:%i, expected:%i.", draw.Palettes[8], defaultColors[8]);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT, draw.Palettes[9] != defaultColors[9], "Draw.Palettes[9]:%i, expected:%i.", draw.Palettes[9], defaultColors[9]);

	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_TEXT_DEFAULT, text.Text.size(), "Text.Text length:%u, expected:0.", text.Text.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_TEXT_DEFAULT, text.Align != textDefault.Align, "Text.Align:%i, expected:%i.", (int)text.Align, (int)textDefault.Align);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_TEXT_DEFAULT, text.FontSelected != textDefault.FontSelected, "Text.FontSelected:%i, expected:%i.", text.FontSelected, textDefault.FontSelected);

	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, image.Temp.metrics() != imageDefault.Temp.metrics(), "Images.Temp metrics:{%u,%u}, expected:{%u,%u}.", image.Temp.metrics().x, image.Temp.metrics().y, imageDefault.Temp.metrics().x, imageDefault.Temp.metrics().y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, image.Temp.size() != imageDefault.Temp.size(), "Images.Temp cell count:%u, expected:%u.", image.Temp.size(), imageDefault.Temp.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, image.Image.metrics() != imageDefault.Image.metrics(), "Images.Image metrics:{%u,%u}, expected:{%u,%u}.", image.Image.metrics().x, image.Image.metrics().y, imageDefault.Image.metrics().x, imageDefault.Image.metrics().y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, image.Image.size() != imageDefault.Image.size(), "Images.Image cell count:%u, expected:%u.", image.Image.size(), imageDefault.Image.size());
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, image.ImageOffset != imageDefault.ImageOffset, "Images.ImageOffset:{%i,%i}, expected:{%i,%i}.", image.ImageOffset.x, image.ImageOffset.y, imageDefault.ImageOffset.x, imageDefault.ImageOffset.y);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, image.ImageAlign != imageDefault.ImageAlign, "Images.ImageAlign:%u, expected:%u.", (::llc::u2_t)image.ImageAlign, (::llc::u2_t)imageDefault.ImageAlign);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, image.ImageInvertX != imageDefault.ImageInvertX, "Images.ImageInvertX:%u, expected:%u.", (::llc::u2_t)image.ImageInvertX, (::llc::u2_t)imageDefault.ImageInvertX);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, image.ImageInvertY != imageDefault.ImageInvertY, "Images.ImageInvertY:%u, expected:%u.", (::llc::u2_t)image.ImageInvertY, (::llc::u2_t)imageDefault.ImageInvertY);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT, image.Rotation != imageDefault.Rotation, "Images.Rotation:%u, expected:%u.", (::llc::u2_t)image.Rotation, (::llc::u2_t)imageDefault.Rotation);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_CHILDREN_DEFAULT, controls.Children[first].size(), "Children[%i] count:%u, expected:0.", first, controls.Children[first].size());

	cnst ::llc::cid_t second = ::llc::controlCreate(controls, defaultColors);
	cnst ::llc::cid_t third = ::llc::controlCreate(controls, defaultColors);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_CREATE_INDEX, second != 1, "Second index:%i, expected:1.", second);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_CREATE_INDEX, third != 2, "Third index:%i, expected:2.", third);
	cnst ::llc::u2_t count = controls.States.size();
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, count != 3, "States count:%u, expected:3.", count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, controls.TextState.size() != count, "TextState count:%u, expected:%u.", controls.TextState.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, controls.Placement.size() != count, "Placement count:%u, expected:%u.", controls.Placement.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, controls.Area.size() != count, "Area count:%u, expected:%u.", controls.Area.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, controls.Constraints.size() != count, "Constraints count:%u, expected:%u.", controls.Constraints.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, controls.Draw.size() != count, "Draw count:%u, expected:%u.", controls.Draw.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, controls.Text.size() != count, "Text count:%u, expected:%u.", controls.Text.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, controls.Images.size() != count, "Images count:%u, expected:%u.", controls.Images.size(), count);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT, controls.Children.size() != count, "Children count:%u, expected:%u.", controls.Children.size(), count);
	rtrn 0;
}
