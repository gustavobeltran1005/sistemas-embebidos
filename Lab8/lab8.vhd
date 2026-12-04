library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

-- Top del Hito 1: LED0 conmuta una vez por cada pulsacion de KEY1.
--
--  KEY(1) -> not -> sincronizador_2ff -> detector_flanco -> registro_led -> LED(0)
--  KEY(0) -> not -> sincronizador_2ff -> rst (activo en alto, sincrono)
--
-- Los pulsadores de la DE0-Nano son activos en bajo (0 = presionado).

entity lab8 is
    port (
        CLOCK_50 : in  std_logic;
        KEY      : in  std_logic_vector(1 downto 0);
        LED      : out std_logic_vector(7 downto 0)
    );
end entity lab8;

architecture estructural of lab8 is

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

    component registro_led is
        port (
            clk      : in  std_logic;
            rst      : in  std_logic;
            conmutar : in  std_logic;
            led      : out std_logic
        );
    end component;

    signal key0_activo_alto : std_logic;  -- KEY0 invertido (asincrono)
    signal key1_activo_alto : std_logic;  -- KEY1 invertido (asincrono)
    signal rst_sync         : std_logic;  -- reset sincronizado, activo en alto
    signal key1_sync        : std_logic;  -- KEY1 sincronizado, activo en alto
    signal pulso_key1       : std_logic;  -- un ciclo por pulsacion
    signal led0_int         : std_logic;

begin

    -- Inversion de polaridad	
    key0_activo_alto <= not KEY(0);
    key1_activo_alto <= not KEY(1);

    u_sync_rst : sincronizador_2ff
        port map (
            clk           => CLOCK_50,
            entrada_async => key0_activo_alto,
            salida_sync   => rst_sync
        );

    u_sync_key1 : sincronizador_2ff
        port map (
            clk           => CLOCK_50,
            entrada_async => key1_activo_alto,
            salida_sync   => key1_sync
        );

    u_detector : detector_flanco
        port map (
            clk     => CLOCK_50,
            rst     => rst_sync,
            entrada => key1_sync,
            pulso   => pulso_key1
        );

    u_led0 : registro_led
        port map (
            clk      => CLOCK_50,
            rst      => rst_sync,
            conmutar => pulso_key1,
            led      => led0_int
        );

    LED(0)          <= led0_int;
    LED(7 downto 1) <= (others => '0');   -- LEDs no usados, apagados

end architecture estructural;