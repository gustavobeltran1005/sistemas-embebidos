-- Copyright (C) 1991-2013 Altera Corporation
-- Your use of Altera Corporation's design tools, logic functions 
-- and other software and tools, and its AMPP partner logic 
-- functions, and any output files from any of the foregoing 
-- (including device programming or simulation files), and any 
-- associated documentation or information are expressly subject 
-- to the terms and conditions of the Altera Program License 
-- Subscription Agreement, Altera MegaCore Function License 
-- Agreement, or other applicable license agreement, including, 
-- without limitation, that your use is for the sole purpose of 
-- programming logic devices manufactured by Altera and sold by 
-- Altera or its authorized distributors.  Please refer to the 
-- applicable agreement for further details.

-- VENDOR "Altera"
-- PROGRAM "Quartus II 64-Bit"
-- VERSION "Version 13.0.1 Build 232 06/12/2013 Service Pack 1 SJ Web Edition"

-- DATE "12/03/2026 19:24:44"

-- 
-- Device: Altera EP4CE22F17C6 Package FBGA256
-- 

-- 
-- This VHDL file should be used for ModelSim-Altera (VHDL) only
-- 

LIBRARY ALTERA;
LIBRARY CYCLONEIVE;
LIBRARY IEEE;
USE ALTERA.ALTERA_PRIMITIVES_COMPONENTS.ALL;
USE CYCLONEIVE.CYCLONEIVE_COMPONENTS.ALL;
USE IEEE.STD_LOGIC_1164.ALL;

ENTITY 	control_acceso_top IS
    PORT (
	CLOCK_50 : IN std_logic;
	KEY : IN std_logic_vector(1 DOWNTO 0);
	SW : IN std_logic_vector(3 DOWNTO 0);
	LED : OUT std_logic_vector(7 DOWNTO 0)
	);
END control_acceso_top;

-- Design Ports Information
-- LED[0]	=>  Location: PIN_A15,	 I/O Standard: 2.5 V,	 Current Strength: Default
-- LED[1]	=>  Location: PIN_A13,	 I/O Standard: 2.5 V,	 Current Strength: Default
-- LED[2]	=>  Location: PIN_B13,	 I/O Standard: 2.5 V,	 Current Strength: Default
-- LED[3]	=>  Location: PIN_A11,	 I/O Standard: 2.5 V,	 Current Strength: Default
-- LED[4]	=>  Location: PIN_D1,	 I/O Standard: 2.5 V,	 Current Strength: Default
-- LED[5]	=>  Location: PIN_F3,	 I/O Standard: 2.5 V,	 Current Strength: Default
-- LED[6]	=>  Location: PIN_B1,	 I/O Standard: 2.5 V,	 Current Strength: Default
-- LED[7]	=>  Location: PIN_L3,	 I/O Standard: 2.5 V,	 Current Strength: Default
-- CLOCK_50	=>  Location: PIN_R8,	 I/O Standard: 2.5 V,	 Current Strength: Default
-- SW[1]	=>  Location: PIN_T8,	 I/O Standard: 2.5 V,	 Current Strength: Default
-- SW[3]	=>  Location: PIN_M15,	 I/O Standard: 2.5 V,	 Current Strength: Default
-- SW[0]	=>  Location: PIN_M1,	 I/O Standard: 2.5 V,	 Current Strength: Default
-- SW[2]	=>  Location: PIN_B9,	 I/O Standard: 2.5 V,	 Current Strength: Default
-- KEY[0]	=>  Location: PIN_J15,	 I/O Standard: 2.5 V,	 Current Strength: Default
-- KEY[1]	=>  Location: PIN_E1,	 I/O Standard: 2.5 V,	 Current Strength: Default


ARCHITECTURE structure OF control_acceso_top IS
SIGNAL gnd : std_logic := '0';
SIGNAL vcc : std_logic := '1';
SIGNAL unknown : std_logic := 'X';
SIGNAL devoe : std_logic := '1';
SIGNAL devclrn : std_logic := '1';
SIGNAL devpor : std_logic := '1';
SIGNAL ww_devoe : std_logic;
SIGNAL ww_devclrn : std_logic;
SIGNAL ww_devpor : std_logic;
SIGNAL ww_CLOCK_50 : std_logic;
SIGNAL ww_KEY : std_logic_vector(1 DOWNTO 0);
SIGNAL ww_SW : std_logic_vector(3 DOWNTO 0);
SIGNAL ww_LED : std_logic_vector(7 DOWNTO 0);
SIGNAL \CLOCK_50~inputclkctrl_INCLK_bus\ : std_logic_vector(3 DOWNTO 0);
SIGNAL \CLOCK_50~input_o\ : std_logic;
SIGNAL \SW[1]~input_o\ : std_logic;
SIGNAL \CLOCK_50~inputclkctrl_outclk\ : std_logic;
SIGNAL \LED[0]~output_o\ : std_logic;
SIGNAL \LED[1]~output_o\ : std_logic;
SIGNAL \LED[2]~output_o\ : std_logic;
SIGNAL \LED[3]~output_o\ : std_logic;
SIGNAL \LED[4]~output_o\ : std_logic;
SIGNAL \LED[5]~output_o\ : std_logic;
SIGNAL \LED[6]~output_o\ : std_logic;
SIGNAL \LED[7]~output_o\ : std_logic;
SIGNAL \KEY[1]~input_o\ : std_logic;
SIGNAL \u_sync_val|etapa1~0_combout\ : std_logic;
SIGNAL \u_sync_val|etapa1~q\ : std_logic;
SIGNAL \u_sync_val|etapa2~q\ : std_logic;
SIGNAL \KEY[0]~input_o\ : std_logic;
SIGNAL \u_sync_rst|etapa1~0_combout\ : std_logic;
SIGNAL \u_sync_rst|etapa1~q\ : std_logic;
SIGNAL \u_sync_rst|etapa2~q\ : std_logic;
SIGNAL \u_detector|entrada_ant~0_combout\ : std_logic;
SIGNAL \u_detector|entrada_ant~q\ : std_logic;
SIGNAL \u_fsm|reg_fstate.ESPERA~0_combout\ : std_logic;
SIGNAL \u_fsm|fstate.ESPERA~q\ : std_logic;
SIGNAL \u_fsm|led_espera~0_combout\ : std_logic;
SIGNAL \SW[2]~input_o\ : std_logic;
SIGNAL \SW[0]~input_o\ : std_logic;
SIGNAL \SW[3]~input_o\ : std_logic;
SIGNAL \Equal0~0_combout\ : std_logic;
SIGNAL \u_fsm|process_1~0_combout\ : std_logic;
SIGNAL \u_fsm|reg_fstate.RECHAZADO~0_combout\ : std_logic;
SIGNAL \u_fsm|fstate.RECHAZADO~q\ : std_logic;
SIGNAL \u_fsm|reg_fstate.ACEPTADO~1_combout\ : std_logic;
SIGNAL \u_fsm|reg_fstate.ACEPTADO~0_combout\ : std_logic;
SIGNAL \u_fsm|reg_fstate.ACEPTADO~2_combout\ : std_logic;
SIGNAL \u_fsm|fstate.ACEPTADO~q\ : std_logic;
SIGNAL \u_fsm|led_aceptado~0_combout\ : std_logic;
SIGNAL \u_fsm|led_rechazado~0_combout\ : std_logic;
SIGNAL \u_fsm|ALT_INV_led_espera~0_combout\ : std_logic;

BEGIN

ww_CLOCK_50 <= CLOCK_50;
ww_KEY <= KEY;
ww_SW <= SW;
LED <= ww_LED;
ww_devoe <= devoe;
ww_devclrn <= devclrn;
ww_devpor <= devpor;

\CLOCK_50~inputclkctrl_INCLK_bus\ <= (vcc & vcc & vcc & \CLOCK_50~input_o\);
\u_fsm|ALT_INV_led_espera~0_combout\ <= NOT \u_fsm|led_espera~0_combout\;

-- Location: IOIBUF_X27_Y0_N22
\CLOCK_50~input\ : cycloneive_io_ibuf
-- pragma translate_off
GENERIC MAP (
	bus_hold => "false",
	simulate_z_as => "z")
-- pragma translate_on
PORT MAP (
	i => ww_CLOCK_50,
	o => \CLOCK_50~input_o\);

-- Location: IOIBUF_X27_Y0_N15
\SW[1]~input\ : cycloneive_io_ibuf
-- pragma translate_off
GENERIC MAP (
	bus_hold => "false",
	simulate_z_as => "z")
-- pragma translate_on
PORT MAP (
	i => ww_SW(1),
	o => \SW[1]~input_o\);

-- Location: CLKCTRL_G18
\CLOCK_50~inputclkctrl\ : cycloneive_clkctrl
-- pragma translate_off
GENERIC MAP (
	clock_type => "global clock",
	ena_register_mode => "none")
-- pragma translate_on
PORT MAP (
	inclk => \CLOCK_50~inputclkctrl_INCLK_bus\,
	devclrn => ww_devclrn,
	devpor => ww_devpor,
	outclk => \CLOCK_50~inputclkctrl_outclk\);

-- Location: IOOBUF_X38_Y34_N16
\LED[0]~output\ : cycloneive_io_obuf
-- pragma translate_off
GENERIC MAP (
	bus_hold => "false",
	open_drain_output => "false")
-- pragma translate_on
PORT MAP (
	i => \u_fsm|ALT_INV_led_espera~0_combout\,
	devoe => ww_devoe,
	o => \LED[0]~output_o\);

-- Location: IOOBUF_X49_Y34_N2
\LED[1]~output\ : cycloneive_io_obuf
-- pragma translate_off
GENERIC MAP (
	bus_hold => "false",
	open_drain_output => "false")
-- pragma translate_on
PORT MAP (
	i => \u_fsm|led_aceptado~0_combout\,
	devoe => ww_devoe,
	o => \LED[1]~output_o\);

-- Location: IOOBUF_X49_Y34_N9
\LED[2]~output\ : cycloneive_io_obuf
-- pragma translate_off
GENERIC MAP (
	bus_hold => "false",
	open_drain_output => "false")
-- pragma translate_on
PORT MAP (
	i => \u_fsm|led_rechazado~0_combout\,
	devoe => ww_devoe,
	o => \LED[2]~output_o\);

-- Location: IOOBUF_X40_Y34_N2
\LED[3]~output\ : cycloneive_io_obuf
-- pragma translate_off
GENERIC MAP (
	bus_hold => "false",
	open_drain_output => "false")
-- pragma translate_on
PORT MAP (
	i => GND,
	devoe => ww_devoe,
	o => \LED[3]~output_o\);

-- Location: IOOBUF_X0_Y25_N9
\LED[4]~output\ : cycloneive_io_obuf
-- pragma translate_off
GENERIC MAP (
	bus_hold => "false",
	open_drain_output => "false")
-- pragma translate_on
PORT MAP (
	i => GND,
	devoe => ww_devoe,
	o => \LED[4]~output_o\);

-- Location: IOOBUF_X0_Y26_N16
\LED[5]~output\ : cycloneive_io_obuf
-- pragma translate_off
GENERIC MAP (
	bus_hold => "false",
	open_drain_output => "false")
-- pragma translate_on
PORT MAP (
	i => GND,
	devoe => ww_devoe,
	o => \LED[5]~output_o\);

-- Location: IOOBUF_X0_Y28_N9
\LED[6]~output\ : cycloneive_io_obuf
-- pragma translate_off
GENERIC MAP (
	bus_hold => "false",
	open_drain_output => "false")
-- pragma translate_on
PORT MAP (
	i => GND,
	devoe => ww_devoe,
	o => \LED[6]~output_o\);

-- Location: IOOBUF_X0_Y10_N23
\LED[7]~output\ : cycloneive_io_obuf
-- pragma translate_off
GENERIC MAP (
	bus_hold => "false",
	open_drain_output => "false")
-- pragma translate_on
PORT MAP (
	i => GND,
	devoe => ww_devoe,
	o => \LED[7]~output_o\);

-- Location: IOIBUF_X0_Y16_N8
\KEY[1]~input\ : cycloneive_io_ibuf
-- pragma translate_off
GENERIC MAP (
	bus_hold => "false",
	simulate_z_as => "z")
-- pragma translate_on
PORT MAP (
	i => ww_KEY(1),
	o => \KEY[1]~input_o\);

-- Location: LCCOMB_X46_Y14_N10
\u_sync_val|etapa1~0\ : cycloneive_lcell_comb
-- Equation(s):
-- \u_sync_val|etapa1~0_combout\ = !\KEY[1]~input_o\

-- pragma translate_off
GENERIC MAP (
	lut_mask => "0000111100001111",
	sum_lutc_input => "datac")
-- pragma translate_on
PORT MAP (
	datac => \KEY[1]~input_o\,
	combout => \u_sync_val|etapa1~0_combout\);

-- Location: FF_X46_Y14_N11
\u_sync_val|etapa1\ : dffeas
-- pragma translate_off
GENERIC MAP (
	is_wysiwyg => "true",
	power_up => "low")
-- pragma translate_on
PORT MAP (
	clk => \CLOCK_50~inputclkctrl_outclk\,
	d => \u_sync_val|etapa1~0_combout\,
	devclrn => ww_devclrn,
	devpor => ww_devpor,
	q => \u_sync_val|etapa1~q\);

-- Location: FF_X46_Y14_N21
\u_sync_val|etapa2\ : dffeas
-- pragma translate_off
GENERIC MAP (
	is_wysiwyg => "true",
	power_up => "low")
-- pragma translate_on
PORT MAP (
	clk => \CLOCK_50~inputclkctrl_outclk\,
	asdata => \u_sync_val|etapa1~q\,
	sload => VCC,
	devclrn => ww_devclrn,
	devpor => ww_devpor,
	q => \u_sync_val|etapa2~q\);

-- Location: IOIBUF_X53_Y14_N1
\KEY[0]~input\ : cycloneive_io_ibuf
-- pragma translate_off
GENERIC MAP (
	bus_hold => "false",
	simulate_z_as => "z")
-- pragma translate_on
PORT MAP (
	i => ww_KEY(0),
	o => \KEY[0]~input_o\);

-- Location: LCCOMB_X46_Y14_N28
\u_sync_rst|etapa1~0\ : cycloneive_lcell_comb
-- Equation(s):
-- \u_sync_rst|etapa1~0_combout\ = !\KEY[0]~input_o\

-- pragma translate_off
GENERIC MAP (
	lut_mask => "0000000011111111",
	sum_lutc_input => "datac")
-- pragma translate_on
PORT MAP (
	datad => \KEY[0]~input_o\,
	combout => \u_sync_rst|etapa1~0_combout\);

-- Location: FF_X46_Y14_N29
\u_sync_rst|etapa1\ : dffeas
-- pragma translate_off
GENERIC MAP (
	is_wysiwyg => "true",
	power_up => "low")
-- pragma translate_on
PORT MAP (
	clk => \CLOCK_50~inputclkctrl_outclk\,
	d => \u_sync_rst|etapa1~0_combout\,
	devclrn => ww_devclrn,
	devpor => ww_devpor,
	q => \u_sync_rst|etapa1~q\);

-- Location: FF_X46_Y14_N13
\u_sync_rst|etapa2\ : dffeas
-- pragma translate_off
GENERIC MAP (
	is_wysiwyg => "true",
	power_up => "low")
-- pragma translate_on
PORT MAP (
	clk => \CLOCK_50~inputclkctrl_outclk\,
	asdata => \u_sync_rst|etapa1~q\,
	sload => VCC,
	devclrn => ww_devclrn,
	devpor => ww_devpor,
	q => \u_sync_rst|etapa2~q\);

-- Location: LCCOMB_X46_Y14_N6
\u_detector|entrada_ant~0\ : cycloneive_lcell_comb
-- Equation(s):
-- \u_detector|entrada_ant~0_combout\ = (!\u_sync_val|etapa2~q\ & !\u_sync_rst|etapa2~q\)

-- pragma translate_off
GENERIC MAP (
	lut_mask => "0000000000001111",
	sum_lutc_input => "datac")
-- pragma translate_on
PORT MAP (
	datac => \u_sync_val|etapa2~q\,
	datad => \u_sync_rst|etapa2~q\,
	combout => \u_detector|entrada_ant~0_combout\);

-- Location: FF_X46_Y14_N7
\u_detector|entrada_ant\ : dffeas
-- pragma translate_off
GENERIC MAP (
	is_wysiwyg => "true",
	power_up => "low")
-- pragma translate_on
PORT MAP (
	clk => \CLOCK_50~inputclkctrl_outclk\,
	d => \u_detector|entrada_ant~0_combout\,
	devclrn => ww_devclrn,
	devpor => ww_devpor,
	q => \u_detector|entrada_ant~q\);

-- Location: LCCOMB_X46_Y14_N14
\u_fsm|reg_fstate.ESPERA~0\ : cycloneive_lcell_comb
-- Equation(s):
-- \u_fsm|reg_fstate.ESPERA~0_combout\ = (!\u_sync_rst|etapa2~q\ & ((\u_fsm|fstate.ESPERA~q\) # ((\u_sync_val|etapa2~q\ & \u_detector|entrada_ant~q\))))

-- pragma translate_off
GENERIC MAP (
	lut_mask => "0000000011111000",
	sum_lutc_input => "datac")
-- pragma translate_on
PORT MAP (
	dataa => \u_sync_val|etapa2~q\,
	datab => \u_detector|entrada_ant~q\,
	datac => \u_fsm|fstate.ESPERA~q\,
	datad => \u_sync_rst|etapa2~q\,
	combout => \u_fsm|reg_fstate.ESPERA~0_combout\);

-- Location: FF_X46_Y14_N15
\u_fsm|fstate.ESPERA\ : dffeas
-- pragma translate_off
GENERIC MAP (
	is_wysiwyg => "true",
	power_up => "low")
-- pragma translate_on
PORT MAP (
	clk => \CLOCK_50~inputclkctrl_outclk\,
	d => \u_fsm|reg_fstate.ESPERA~0_combout\,
	devclrn => ww_devclrn,
	devpor => ww_devpor,
	q => \u_fsm|fstate.ESPERA~q\);

-- Location: LCCOMB_X46_Y14_N20
\u_fsm|led_espera~0\ : cycloneive_lcell_comb
-- Equation(s):
-- \u_fsm|led_espera~0_combout\ = (\u_fsm|fstate.ESPERA~q\) # (\u_sync_rst|etapa2~q\)

-- pragma translate_off
GENERIC MAP (
	lut_mask => "1111111110101010",
	sum_lutc_input => "datac")
-- pragma translate_on
PORT MAP (
	dataa => \u_fsm|fstate.ESPERA~q\,
	datad => \u_sync_rst|etapa2~q\,
	combout => \u_fsm|led_espera~0_combout\);

-- Location: IOIBUF_X25_Y34_N8
\SW[2]~input\ : cycloneive_io_ibuf
-- pragma translate_off
GENERIC MAP (
	bus_hold => "false",
	simulate_z_as => "z")
-- pragma translate_on
PORT MAP (
	i => ww_SW(2),
	o => \SW[2]~input_o\);

-- Location: IOIBUF_X0_Y16_N22
\SW[0]~input\ : cycloneive_io_ibuf
-- pragma translate_off
GENERIC MAP (
	bus_hold => "false",
	simulate_z_as => "z")
-- pragma translate_on
PORT MAP (
	i => ww_SW(0),
	o => \SW[0]~input_o\);

-- Location: IOIBUF_X53_Y17_N15
\SW[3]~input\ : cycloneive_io_ibuf
-- pragma translate_off
GENERIC MAP (
	bus_hold => "false",
	simulate_z_as => "z")
-- pragma translate_on
PORT MAP (
	i => ww_SW(3),
	o => \SW[3]~input_o\);

-- Location: LCCOMB_X28_Y14_N12
\Equal0~0\ : cycloneive_lcell_comb
-- Equation(s):
-- \Equal0~0_combout\ = (\SW[1]~input_o\ & (!\SW[2]~input_o\ & (!\SW[0]~input_o\ & \SW[3]~input_o\)))

-- pragma translate_off
GENERIC MAP (
	lut_mask => "0000001000000000",
	sum_lutc_input => "datac")
-- pragma translate_on
PORT MAP (
	dataa => \SW[1]~input_o\,
	datab => \SW[2]~input_o\,
	datac => \SW[0]~input_o\,
	datad => \SW[3]~input_o\,
	combout => \Equal0~0_combout\);

-- Location: LCCOMB_X46_Y14_N24
\u_fsm|process_1~0\ : cycloneive_lcell_comb
-- Equation(s):
-- \u_fsm|process_1~0_combout\ = (\u_detector|entrada_ant~q\ & \u_sync_val|etapa2~q\)

-- pragma translate_off
GENERIC MAP (
	lut_mask => "1010101000000000",
	sum_lutc_input => "datac")
-- pragma translate_on
PORT MAP (
	dataa => \u_detector|entrada_ant~q\,
	datad => \u_sync_val|etapa2~q\,
	combout => \u_fsm|process_1~0_combout\);

-- Location: LCCOMB_X46_Y14_N8
\u_fsm|reg_fstate.RECHAZADO~0\ : cycloneive_lcell_comb
-- Equation(s):
-- \u_fsm|reg_fstate.RECHAZADO~0_combout\ = (!\u_sync_rst|etapa2~q\ & ((\u_fsm|process_1~0_combout\ & (!\Equal0~0_combout\)) # (!\u_fsm|process_1~0_combout\ & ((\u_fsm|fstate.RECHAZADO~q\)))))

-- pragma translate_off
GENERIC MAP (
	lut_mask => "0001000101010000",
	sum_lutc_input => "datac")
-- pragma translate_on
PORT MAP (
	dataa => \u_sync_rst|etapa2~q\,
	datab => \Equal0~0_combout\,
	datac => \u_fsm|fstate.RECHAZADO~q\,
	datad => \u_fsm|process_1~0_combout\,
	combout => \u_fsm|reg_fstate.RECHAZADO~0_combout\);

-- Location: FF_X46_Y14_N9
\u_fsm|fstate.RECHAZADO\ : dffeas
-- pragma translate_off
GENERIC MAP (
	is_wysiwyg => "true",
	power_up => "low")
-- pragma translate_on
PORT MAP (
	clk => \CLOCK_50~inputclkctrl_outclk\,
	d => \u_fsm|reg_fstate.RECHAZADO~0_combout\,
	devclrn => ww_devclrn,
	devpor => ww_devpor,
	q => \u_fsm|fstate.RECHAZADO~q\);

-- Location: LCCOMB_X46_Y14_N26
\u_fsm|reg_fstate.ACEPTADO~1\ : cycloneive_lcell_comb
-- Equation(s):
-- \u_fsm|reg_fstate.ACEPTADO~1_combout\ = (!\u_fsm|fstate.RECHAZADO~q\ & \u_fsm|fstate.ESPERA~q\)

-- pragma translate_off
GENERIC MAP (
	lut_mask => "0000111100000000",
	sum_lutc_input => "datac")
-- pragma translate_on
PORT MAP (
	datac => \u_fsm|fstate.RECHAZADO~q\,
	datad => \u_fsm|fstate.ESPERA~q\,
	combout => \u_fsm|reg_fstate.ACEPTADO~1_combout\);

-- Location: LCCOMB_X46_Y14_N16
\u_fsm|reg_fstate.ACEPTADO~0\ : cycloneive_lcell_comb
-- Equation(s):
-- \u_fsm|reg_fstate.ACEPTADO~0_combout\ = (\u_detector|entrada_ant~q\ & (\Equal0~0_combout\)) # (!\u_detector|entrada_ant~q\ & (((!\u_fsm|fstate.RECHAZADO~q\ & \u_fsm|fstate.ESPERA~q\))))

-- pragma translate_off
GENERIC MAP (
	lut_mask => "1010101000110000",
	sum_lutc_input => "datac")
-- pragma translate_on
PORT MAP (
	dataa => \Equal0~0_combout\,
	datab => \u_fsm|fstate.RECHAZADO~q\,
	datac => \u_fsm|fstate.ESPERA~q\,
	datad => \u_detector|entrada_ant~q\,
	combout => \u_fsm|reg_fstate.ACEPTADO~0_combout\);

-- Location: LCCOMB_X46_Y14_N30
\u_fsm|reg_fstate.ACEPTADO~2\ : cycloneive_lcell_comb
-- Equation(s):
-- \u_fsm|reg_fstate.ACEPTADO~2_combout\ = (!\u_sync_rst|etapa2~q\ & ((\u_sync_val|etapa2~q\ & ((\u_fsm|reg_fstate.ACEPTADO~0_combout\))) # (!\u_sync_val|etapa2~q\ & (\u_fsm|reg_fstate.ACEPTADO~1_combout\))))

-- pragma translate_off
GENERIC MAP (
	lut_mask => "0101010000010000",
	sum_lutc_input => "datac")
-- pragma translate_on
PORT MAP (
	dataa => \u_sync_rst|etapa2~q\,
	datab => \u_sync_val|etapa2~q\,
	datac => \u_fsm|reg_fstate.ACEPTADO~1_combout\,
	datad => \u_fsm|reg_fstate.ACEPTADO~0_combout\,
	combout => \u_fsm|reg_fstate.ACEPTADO~2_combout\);

-- Location: FF_X46_Y14_N31
\u_fsm|fstate.ACEPTADO\ : dffeas
-- pragma translate_off
GENERIC MAP (
	is_wysiwyg => "true",
	power_up => "low")
-- pragma translate_on
PORT MAP (
	clk => \CLOCK_50~inputclkctrl_outclk\,
	d => \u_fsm|reg_fstate.ACEPTADO~2_combout\,
	devclrn => ww_devclrn,
	devpor => ww_devpor,
	q => \u_fsm|fstate.ACEPTADO~q\);

-- Location: LCCOMB_X46_Y14_N12
\u_fsm|led_aceptado~0\ : cycloneive_lcell_comb
-- Equation(s):
-- \u_fsm|led_aceptado~0_combout\ = (\u_fsm|fstate.ACEPTADO~q\ & !\u_sync_rst|etapa2~q\)

-- pragma translate_off
GENERIC MAP (
	lut_mask => "0000101000001010",
	sum_lutc_input => "datac")
-- pragma translate_on
PORT MAP (
	dataa => \u_fsm|fstate.ACEPTADO~q\,
	datac => \u_sync_rst|etapa2~q\,
	combout => \u_fsm|led_aceptado~0_combout\);

-- Location: LCCOMB_X46_Y14_N22
\u_fsm|led_rechazado~0\ : cycloneive_lcell_comb
-- Equation(s):
-- \u_fsm|led_rechazado~0_combout\ = (\u_fsm|fstate.RECHAZADO~q\ & !\u_sync_rst|etapa2~q\)

-- pragma translate_off
GENERIC MAP (
	lut_mask => "0000000010101010",
	sum_lutc_input => "datac")
-- pragma translate_on
PORT MAP (
	dataa => \u_fsm|fstate.RECHAZADO~q\,
	datad => \u_sync_rst|etapa2~q\,
	combout => \u_fsm|led_rechazado~0_combout\);

ww_LED(0) <= \LED[0]~output_o\;

ww_LED(1) <= \LED[1]~output_o\;

ww_LED(2) <= \LED[2]~output_o\;

ww_LED(3) <= \LED[3]~output_o\;

ww_LED(4) <= \LED[4]~output_o\;

ww_LED(5) <= \LED[5]~output_o\;

ww_LED(6) <= \LED[6]~output_o\;

ww_LED(7) <= \LED[7]~output_o\;
END structure;


