-- =============================================================
-- Laboratorio 7 - Hito 2
-- Entidad: sumador_completo (1 bit)
-- Arquitectura: dos medios sumadores (entidad lab7hito1)
-- y una asignacion concurrente que combina los acarreos parciales.
-- =============================================================
library ieee;
use ieee.std_logic_1164.all;

entity sumador_completo is
    port (
        A    : in  std_logic;
        B    : in  std_logic;
        Cin  : in  std_logic;
        S    : out std_logic;
        Cout : out std_logic
    );
end entity sumador_completo;

architecture estructural of sumador_completo is
    -- Senales internas que unen las dos instancias
    signal s1 : std_logic;  -- suma parcial de A + B
    signal c1 : std_logic;  -- acarreo de A + B
    signal c2 : std_logic;  -- acarreo de s1 + Cin
begin

    -- Primer medio sumador: suma A y B
    ms1 : entity work.lab7hito1
        port map (
            A => A,
            B => B,
            S => s1,
            C => c1
        );

    -- Segundo medio sumador: suma el resultado parcial con Cin
    ms2 : entity work.lab7hito1
        port map (
            A => s1,
            B => Cin,
            S => S,
            C => c2
        );

    -- Acarreo de salida: hay acarreo si lo genero alguno de los dos
    Cout <= c1 or c2;

end architecture estructural;
