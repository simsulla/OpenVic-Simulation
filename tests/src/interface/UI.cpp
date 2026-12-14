#include "openvic-simulation/interface/UI.hpp"

#include <filesystem>

#include "openvic-simulation/DefinitionManager.hpp"
#include "openvic-simulation/dataloader/Dataloader.hpp"

#include <snitch/snitch_macros_check.hpp>
#include <snitch/snitch_macros_test_case.hpp>

using namespace OpenVic;
using namespace OpenVic::GFX;

namespace {
	std::filesystem::path interface_fixture(std::string_view file_name) {
		return std::filesystem::path { OPENVIC_TEST_FIXTURE_DIR } / "interface" / file_name;
	}
}

TEST_CASE("interface gfx files load sprites and fonts", "[interface][gfx]") {
	DefinitionManager definition_manager {};
	UIManager& ui_manager = definition_manager.get_ui_manager();

	REQUIRE(ui_manager.get_sprite_count() == 0);
	REQUIRE(ui_manager.get_font_count() == 0);

	REQUIRE(ui_manager.load_gfx_file(Dataloader::parse_defines(interface_fixture("test.gfx")).get_file_node()));

	CHECK(ui_manager.get_sprite_count() == 6);
	CHECK(ui_manager.get_font_count() == 1);
	CHECK(ui_manager.get_object_count() == 0);

	IconTextureSprite const* icon_sprite = ui_manager.get_cast_sprite_by_identifier<IconTextureSprite>("GFX_test_icon");
	REQUIRE(icon_sprite != nullptr);
	CHECK(icon_sprite->get_texture_file() == "gfx/interface/test_icon.tga");
	CHECK(icon_sprite->get_no_of_frames() == NO_FRAMES);

	IconTextureSprite const* framed_sprite =
		ui_manager.get_cast_sprite_by_identifier<IconTextureSprite>("GFX_test_icon_frames");
	REQUIRE(framed_sprite != nullptr);
	CHECK(framed_sprite->get_no_of_frames() == 2);

	ProgressBar const* progress_bar = ui_manager.get_cast_sprite_by_identifier<ProgressBar>("GFX_test_progress");
	REQUIRE(progress_bar != nullptr);
	CHECK(progress_bar->get_size().x == 64);
	CHECK(progress_bar->get_size().y == 8);

	Font const* font = ui_manager.get_font_by_identifier("test_font");
	REQUIRE(font != nullptr);
	CHECK(font->get_fontname() == "garamond_16");
	CHECK(font->get_height() == 16);

	CHECK_FALSE(ui_manager.sprites_are_locked());
	ui_manager.lock_gfx_registries();
	CHECK(ui_manager.sprites_are_locked());
	CHECK(ui_manager.fonts_are_locked());
	CHECK(ui_manager.objects_are_locked());
}

TEST_CASE("interface gui files require locked gfx registries", "[interface][gui]") {
	DefinitionManager definition_manager {};
	UIManager& ui_manager = definition_manager.get_ui_manager();

	CHECK_FALSE(ui_manager.load_gui_file(
		"test", Dataloader::parse_defines(interface_fixture("test.gui")).get_file_node()
	));
	CHECK(ui_manager.get_scene_count() == 0);
}

TEST_CASE("interface gui files load scenes, elements and positions", "[interface][gui]") {
	DefinitionManager definition_manager {};
	UIManager& ui_manager = definition_manager.get_ui_manager();

	REQUIRE(ui_manager.load_gfx_file(Dataloader::parse_defines(interface_fixture("test.gfx")).get_file_node()));
	ui_manager.lock_gfx_registries();
	REQUIRE(ui_manager.load_gui_file("test", Dataloader::parse_defines(interface_fixture("test.gui")).get_file_node()));

	CHECK(ui_manager.get_scene_count() == 1);
	GUI::Scene const* scene = ui_manager.get_scene_by_identifier("test");
	REQUIRE(scene != nullptr);
	CHECK(scene->get_name() == "test");
	CHECK(scene->get_scene_element_count() == 3);
	CHECK(scene->get_scene_position_count() == 1);

	GUI::Window const* window = scene->get_cast_scene_element_by_identifier<GUI::Window>("test_window");
	REQUIRE(window != nullptr);
	CHECK(window->get_size().x == fixed_point_t { 400 });
	CHECK(window->get_size().y == fixed_point_t { 200 });
	CHECK(window->get_window_element_count() == 1);
	REQUIRE(window->get_cast_window_element_by_identifier<GUI::Icon>("test_child_icon") != nullptr);

	GUI::Icon const* icon = scene->get_cast_scene_element_by_identifier<GUI::Icon>("test_icon");
	REQUIRE(icon != nullptr);
	REQUIRE(icon->get_sprite() != nullptr);
	CHECK(icon->get_sprite()->get_name() == "GFX_test_icon");
	CHECK(icon->get_position().x == fixed_point_t { 4 });
	CHECK(icon->get_position().y == fixed_point_t { 4 });

	GUI::Button const* button = scene->get_cast_scene_element_by_identifier<GUI::Button>("test_button");
	REQUIRE(button != nullptr);
	CHECK(button->get_text() == "TEST");
	REQUIRE(button->get_font() != nullptr);
	CHECK(button->get_font()->get_identifier() == "test_font");

	GUI::Position const* position = scene->get_scene_position_by_identifier("test_position");
	REQUIRE(position != nullptr);
	CHECK(position->get_position().x == fixed_point_t { 10 });
	CHECK(position->get_position().y == fixed_point_t { 20 });
}
