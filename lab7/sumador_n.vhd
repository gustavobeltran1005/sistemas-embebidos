-- =============================================================
-- Laboratorio 7 - Hito 4
-- Entidad: sumador_n
-- Sumador de N bits con acarreo propagado, parametrizable.
-- Reutiliza sumador_completo mediante for generate (N instancias).
-- Para obtener 2 o 4 bits se cambia SOLO el generico N.
-- =============================================================
library ieee;
use ieee.std_logic_1164.all;

entity sumador_n is
    generic (
        N : positive := 4                       -- cantidad de bits
    );
    port (
        A    : in  std_logic_vector(N-1 downto 0);
        B    : in  std_logic_vector(N-1 downto 0);
        Cin  : in  std_logic;
        S    : out std_logic_vector(N-1 downto 0);
        Cout : out std_logic
    );
end entity sumador_n;

architecture estructural of sumador_n is

    signal c : std_logic_vector(N downto 0);
begin

    c(0) <= Cin;

    etapas : for i in 0 to N-1 generate
        fa : entity work.sumador_completo
            port map (
                A    => A(i),
                B    => B(i),
                Cin  => c(i),
                S    => S(i),
                Cout => c(i+1)
            );
    end generate etapas;

    Cout <= c(N);

end architecture estructural;
