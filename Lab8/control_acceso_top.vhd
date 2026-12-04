library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

entity control_acceso_top is
    port (
        CLOCK_50 : in  std_logic;
        KEY      : in  std_logic_vector(1 downto 0);
        SW       : in  std_logic_vector(3 downto 0);
        LED      : out std_logic_vector(7 downto 0)
    );
end entity control_acceso_top;

architecture estructural of control_acceso_top is

    component sincronizador_2ff is
        port (
            clk           : in  std_logic;
            entrada_async : in  std_logic;
            salida_sync   : out std_logic
        );
    end component;

    component detector_flanco is
        port (
            clk     : in  std_logic;
            rst     : in  std_logic;
            entrada : in  std_logic;
            pulso   : out std_logic
        );
    end component;

    -- Generada desde fsm_acceso.smf (State Machine Editor)
    component fsm_acceso is
        port (
            clock         : in  std_logic;
            reset         : in  std_logic;
            validar       : in  std_logic;
            codigo_ok     : in  std_logic;
            led_espera    : out std_logic;
            led_aceptado  : out std_logic;
            led_rechazado : out std_logic
        );
    end component;

    constant CODIGO_AUTORIZADO : std_logic_vector(3 downto 0) := "1010";

    signal key0_activo_alto : std_logic;
    signal key1_activo_alto : std_logic;
    signal reset_sync       : std_logic;  -- reset FSM: sincrono, activo en alto
    signal key1_sync        : std_logic;
    signal validar          : std_logic;  -- pulso de un ciclo
    signal codigo_ok        : std_logic;
    signal led_espera       : std_logic;
    signal led_aceptado     : std_logic;
    signal led_rechazado    : std_logic;

begin

    -- Inversion de polaridad de los pulsadores (activos en bajo)
    key0_activo_alto <= not KEY(0);
    key1_activo_alto <= not KEY(1);

    -- KEY0: invertir + sincronizar = reset (sin detector: se mantiene
    -- activo mientras el pulsador esta presionado)
    u_sync_rst : sincronizador_2ff
        port map (
            clk           => CLOCK_50,
            entrada_async => key0_activo_alto,
            salida_sync   => reset_sync
        );

    -- KEY1: invertir + sincronizar + detector de flanco = validar
    u_sync_val : sincronizador_2ff
        port map (
            clk           => CLOCK_50,
            entrada_async => key1_activo_alto,
            salida_sync   => key1_sync
        );

    u_detector : detector_flanco
        port map (
            clk     => CLOCK_50,
            rst     => reset_sync,
            entrada => key1_sync,
            pulso   => validar
        );

    -- Comparacion del codigo FUERA de la FSM (decision del Hito 2)
    codigo_ok <= '1' when SW = CODIGO_AUTORIZADO else '0';

    u_fsm : fsm_acceso
        port map (
            clock         => CLOCK_50,
            reset         => reset_sync,
            validar       => validar,
            codigo_ok     => codigo_ok,
            led_espera    => led_espera,
            led_aceptado  => led_aceptado,
            led_rechazado => led_rechazado
        );

    LED(0)          <= led_espera;
    LED(1)          <= led_aceptado;
    LED(2)          <= led_rechazado;
    LED(7 downto 3) <= (others => '0');   -- LEDs no usados, apagados

end architecture estructural;
