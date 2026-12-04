-- =============================================================
-- Laboratorio 7 - Hito 1
-- Testbench: tb_medio_sumador (sin puertos)
-- Verifica las 4 combinaciones de A y B mediante assert.
-- =============================================================
library ieee;
use ieee.std_logic_1164.all;

entity tb_medio_sumador is
end entity tb_medio_sumador;

architecture sim of tb_medio_sumador is
    -- Senales que conectan el testbench con el DUT
    signal A, B : std_logic := '0';
    signal S, C : std_logic;
begin

    -- Instancia del dispositivo bajo prueba (DUT)
    dut : entity work.lab7hito1
        port map (
            A => A,
            B => B,
            S => S,
            C => C
        );

    estimulos : process

        -- Comprueba una salida y, si no coincide, informa entradas,
        -- nombre de la salida, valor obtenido y valor esperado.
        procedure verificar (nombre   : in string;
                             obtenido : in std_logic;
                             esperado : in std_logic) is
        begin
            assert obtenido = esperado
                report "ERROR con A=" & std_logic'image(A) &
                       " B=" & std_logic'image(B) &
                       ": salida " & nombre &
                       " obtenido=" & std_logic'image(obtenido) &
                       " esperado=" & std_logic'image(esperado)
                severity error;
        end procedure verificar;

    begin
        -- Caso 1: A=0, B=0 -> S=0, C=0
        A <= '0'; B <= '0';
        wait for 10 ns;            -- esperar la actualizacion de las salidas
        verificar("S", S, '0');
        verificar("C", C, '0');

        -- Caso 2: A=0, B=1 -> S=1, C=0
        A <= '0'; B <= '1';
        wait for 10 ns;
        verificar("S", S, '1');
        verificar("C", C, '0');

        -- Caso 3: A=1, B=0 -> S=1, C=0
        A <= '1'; B <= '0';
        wait for 10 ns;
        verificar("S", S, '1');
        verificar("C", C, '0');

        -- Caso 4: A=1, B=1 -> S=0, C=1
        A <= '1'; B <= '1';
        wait for 10 ns;
        verificar("S", S, '0');
        verificar("C", C, '1');  

        -- Mensaje final: aparece siempre, haya o no errores
        report "Fin de tb_medio_sumador: se comprobaron las 4 combinaciones."
            severity note;
		  wait for 10 ns;
        wait;                      -- detiene el proceso (fin de la simulacion)
    end process estimulos;

end architecture sim;
