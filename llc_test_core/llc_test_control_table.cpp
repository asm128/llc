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
	LLC_TEST_CHECK(errors, CONTROL_TABLE_TEST_RESULT_EMPTY
		, controls.States.size() || controls.TextState.size() || controls.Placement.size() || controls.Area.size() || controls.Constraints.size()
		|| controls.Draw.size() || controls.Text.size() || controls.Images.size() || controls.Children.size() || controls.EventQueue.size());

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
	LLC_TEST_CHECK(errors, CONTROL_TABLE_TEST_RESULT_STATE_DEFAULT, state.Parent != ::llc::CID_INVALID || state.Flag || state.Mask != ::llc::GUI_CONTROL_FLAG_All);
	LLC_TEST_CHECK(errors, CONTROL_TABLE_TEST_RESULT_TEXT_STATE_DEFAULT, controls.TextState[first].size());
	LLC_TEST_CHECK(errors, CONTROL_TABLE_TEST_RESULT_PLACEMENT_DEFAULT
		, placement.Area != placementDefault.Area || placement.Margin != placementDefault.Margin || placement.Border != placementDefault.Border
		|| placement.Align != placementDefault.Align || placement.RelativeBorderSize != placementDefault.RelativeBorderSize
		|| placement.RelativeMarginSize != placementDefault.RelativeMarginSize || placement.RelativeMetrics != placementDefault.RelativeMetrics);
	LLC_TEST_CHECK(errors, CONTROL_TABLE_TEST_RESULT_AREA_DEFAULT
		, area.Total.Local != areaDefault.Total.Local || area.Total.Global != areaDefault.Total.Global
		|| area.Client.Local != areaDefault.Client.Local || area.Client.Global != areaDefault.Client.Global || area.Text != areaDefault.Text
		|| area.Rectangles[0] != areaDefault.Rectangles[0] || area.Rectangles[::llc::GUI_CONTROL_AREA_OLD_COUNT - 1] != areaDefault.Rectangles[::llc::GUI_CONTROL_AREA_OLD_COUNT - 1]
		|| area.Triangles[0] != areaDefault.Triangles[0] || area.Triangles[7] != areaDefault.Triangles[7]);
	LLC_TEST_CHECK(errors, CONTROL_TABLE_TEST_RESULT_CONSTRAINT_DEFAULT
		, constraints.AttachSizeToControl != constraintDefault.AttachSizeToControl || constraints.AttachSizeToText != constraintDefault.AttachSizeToText
		|| constraints.DockToControl != constraintDefault.DockToControl || constraints.SizeMinMax != constraintDefault.SizeMinMax);
	LLC_TEST_CHECK(errors, CONTROL_TABLE_TEST_RESULT_DRAW_DEFAULT
		, draw.ColorMode || draw.FrameOut || draw.NoBorder || draw.NoClient || draw.UseNewPalettes || draw.ColorTheme || draw.Palettes != defaultColors);
	LLC_TEST_CHECK(errors, CONTROL_TABLE_TEST_RESULT_TEXT_DEFAULT
		, text.Text.size() || text.Align != textDefault.Align || text.FontSelected != textDefault.FontSelected);
	LLC_TEST_CHECK(errors, CONTROL_TABLE_TEST_RESULT_IMAGE_DEFAULT
		, image.Temp.metrics() != imageDefault.Temp.metrics() || image.Temp.size() || image.Image.metrics() != imageDefault.Image.metrics() || image.Image.size()
		|| image.ImageOffset != imageDefault.ImageOffset || image.ImageAlign != imageDefault.ImageAlign || image.ImageInvertX || image.ImageInvertY || image.Rotation);
	LLC_TEST_CHECK(errors, CONTROL_TABLE_TEST_RESULT_CHILDREN_DEFAULT, controls.Children[first].size());

	cnst ::llc::cid_t second = ::llc::controlCreate(controls, defaultColors);
	cnst ::llc::cid_t third = ::llc::controlCreate(controls, defaultColors);
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_CREATE_INDEX, second != 1 || third != 2, "Second:%i third:%i expected:1,2.", second, third);
	cnst ::llc::u2_t count = controls.States.size();
	LLC_TEST_CHECKF(errors, CONTROL_TABLE_TEST_RESULT_PARALLEL_COUNT
		, count != 3 || controls.TextState.size() != count || controls.Placement.size() != count || controls.Area.size() != count
		|| controls.Constraints.size() != count || controls.Draw.size() != count || controls.Text.size() != count
		|| controls.Images.size() != count || controls.Children.size() != count
		, "States:%u TextState:%u Placement:%u Area:%u Constraints:%u Draw:%u Text:%u Images:%u Children:%u."
		, controls.States.size(), controls.TextState.size(), controls.Placement.size(), controls.Area.size(), controls.Constraints.size()
		, controls.Draw.size(), controls.Text.size(), controls.Images.size(), controls.Children.size());
	rtrn 0;
}
