-- =============================================================
-- Laboratorio 7 - Hito 5
-- Testbench reutilizable: tb_sumador_n (sin puertos)
-- Recorre TODAS las combinaciones de A, B y Cin con tres for
-- anidados y compara (Cout & S) con A + B + Cin.
--   N = 4 -> 16 x 16 x 2 = 512 casos
--   N = 2 ->  4 x  4 x 2 =  32 casos
-- Para verificar sumador4_bdf: dejar N = 4, comentar la instancia
-- de sumador_n y descomentar la de sumador4_bdf (solo una activa).
-- =============================================================
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;

entity tb_sumador_n is
end entity tb_sumador_n;

architecture sim of tb_sumador_n is
    -- Ancho del sumador bajo prueba: cambiar a 2 para la prueba de 32 casos
    constant N       : positive := 4;
    constant MAX_VAL : integer  := 2**N - 1;   -- mayor valor de A y B

    signal A, B : std_logic_vector(N-1 downto 0) := (others => '0');
    signal Cin  : std_logic := '0';
    signal S    : std_logic_vector(N-1 downto 0);
    signal Cout : std_logic;
begin

    -- ---------- UUT 1: sumador parametrizable (VHDL) ----------
    uut : entity work.sumador_n
        generic map (N => N)
        port map (
            A    => A,
            B    => B,
            Cin  => Cin,
            S    => S,
            Cout => Cout
        );

    -- ---------- UUT 2: diseno grafico (usar con N = 4) ----------
    -- uut : entity work.sumador4_bdf
    --     port map (
    --         A    => A,
    --         B    => B,
    --         Cin  => Cin,
    --         S    => S,
    --         Cout => Cout
    --     );

    estimulos : process
        variable resultado_esperado : integer;
        variable esperado_vec       : std_logic_vector(N downto 0);
        variable obtenido_vec       : std_logic_vector(N downto 0);
        variable casos              : integer := 0;
        variable errores            : integer := 0;
    begin
        for a_int in 0 to MAX_VAL loop
            for b_int in 0 to MAX_VAL loop
                for cin_int in 0 to 1 loop
                    A <= std_logic_vector(to_unsigned(a_int, N));
                    B <= std_logic_vector(to_unsigned(b_int, N));
                    if cin_int = 1 then
                        Cin <= '1';
                    else
                        Cin <= '0';
                    end if;

                    wait for 10 ns;   -- esperar la actualizacion de las salidas

                    resultado_esperado := a_int + b_int + cin_int;
                    esperado_vec := std_logic_vector(to_unsigned(resultado_esperado, N+1));
                    obtenido_vec := Cout & S;
                    casos := casos + 1;

                    if obtenido_vec /= esperado_vec then
                        errores := errores + 1;
                    end if;

                    assert obtenido_vec = esperado_vec
                        report "ERROR: A=" & integer'image(a_int) &
                               " B=" & integer'image(b_int) &
                               " Cin=" & integer'image(cin_int) &
                               " -> (Cout&S) obtenido=" &
                               integer'image(to_integer(unsigned(obtenido_vec))) &
                               " esperado=" & integer'image(resultado_esperado)
                        severity error;
                end loop;
            end loop;
        end loop;

        -- Confirmacion final: solo despues de completar todas las pruebas
        report "Fin de tb_sumador_n: N=" & integer'image(N) &
               ", casos probados=" & integer'image(casos) &
               ", errores=" & integer'image(errores)
            severity note;

        wait;  -- fin de la simulacion
    end process estimulos;

end architecture sim;
