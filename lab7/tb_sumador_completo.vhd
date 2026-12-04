-- =============================================================
-- Laboratorio 7 - Hito 2
-- Testbench: tb_sumador_completo (sin puertos)
-- Recorre las 8 combinaciones de A, B y Cin con un for loop
-- y verifica S y Cout mediante assert.
-- =============================================================
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;

entity tb_sumador_completo is
end entity tb_sumador_completo;

architecture sim of tb_sumador_completo is
    signal A, B, Cin : std_logic := '0';
    signal S, Cout   : std_logic;
begin

    -- Dispositivo bajo prueba
    dut : entity work.sumador_completo
        port map (
            A    => A,
            B    => B,
            Cin  => Cin,
            S    => S,
            Cout => Cout
        );

    estimulos : process
        variable entradas   : std_logic_vector(2 downto 0);
        variable esperado   : unsigned(1 downto 0);  -- (1)=Cout, (0)=S
        variable s_esp      : std_logic;
        variable cout_esp   : std_logic;
        variable errores    : integer := 0;
    begin
        for i in 0 to 7 loop
            -- Convertir el indice en un vector de 3 bits: A B Cin
            entradas := std_logic_vector(to_unsigned(i, 3));
            A   <= entradas(2);
            B   <= entradas(1);
            Cin <= entradas(0);

            wait for 10 ns;  -- esperar la actualizacion de las salidas

            -- Valor esperado: A + B + Cin como numero de 2 bits
            esperado := ("0" & entradas(2)) + ("0" & entradas(1)) + ("0" & entradas(0));
            s_esp    := esperado(0);
            cout_esp := esperado(1);

            -- Comprobacion de S
            if S /= s_esp then
                errores := errores + 1;
            end if;
            assert S = s_esp
                report "Caso " & integer'image(i) &
                       ": A=" & std_logic'image(A) &
                       " B=" & std_logic'image(B) &
                       " Cin=" & std_logic'image(Cin) &
                       " -> salida S obtenido=" & std_logic'image(S) &
                       " esperado=" & std_logic'image(s_esp)
                severity error;

            -- Comprobacion de Cout
            if Cout /= cout_esp then
                errores := errores + 1;
            end if;
            assert Cout = cout_esp
                report "Caso " & integer'image(i) &
                       ": A=" & std_logic'image(A) &
                       " B=" & std_logic'image(B) &
                       " Cin=" & std_logic'image(Cin) &
                       " -> salida Cout obtenido=" & std_logic'image(Cout) &
                       " esperado=" & std_logic'image(cout_esp)
                severity error;
        end loop;

        -- Resumen final
        report "Fin de tb_sumador_completo: 8 combinaciones verificadas, errores = " &
               integer'image(errores)
            severity note;

        wait for 10 ns;  -- margen para ver el ultimo caso en la forma de onda
        wait;            -- fin de la simulacion
    end process estimulos;

end architecture sim;
