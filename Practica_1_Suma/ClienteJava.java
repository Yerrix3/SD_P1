
import java.io.*;
import java.net.*;
import java.util.Scanner;
//HERNANDEZ ARZATE JOB GERARDO

public class ClienteJava {

    public static void main(String[] args) {
        String host = "127.0.0.1";  // Localhost
        int puerto = 5000;          // ¡PUERTO 5000!
        Scanner scanner = new Scanner(System.in);

        System.out.println("=== CLIENTE JAVA ===");

        try (Socket socket = new Socket(host, puerto); BufferedReader entrada = new BufferedReader(new InputStreamReader(socket.getInputStream())); PrintWriter salida = new PrintWriter(socket.getOutputStream(), true)) {

            System.out.println("Conectado al servidor " + host + ":" + puerto);
            System.out.println("Envía números enteros (0 para terminar):");

            while (true) {
                // Leer número del usuario
                System.out.print("Número a enviar: ");
                int numero = scanner.nextInt();

                // Enviar número al servidor
                salida.println(numero);  // println ya incluye \n
                System.out.println("Enviado: " + numero);

                // Si es 0, terminar
                if (numero == 0) {
                    System.out.println("Enviado 0. Terminando conexión...");
                    break;
                }

                // Recibir respuesta del servidor
                String respuesta = entrada.readLine();
                if (respuesta != null) {
                    int numeroRespuesta = Integer.parseInt(respuesta.trim());
                    System.out.println("Respuesta del servidor: " + numeroRespuesta);
                    System.out.println("---");
                } else {
                    System.out.println("Servidor cerró la conexión");
                    break;
                }
            }

        } catch (IOException e) {
            System.out.println("Error de conexión: " + e.getMessage());
        } catch (NumberFormatException e) {
            System.out.println("Error en formato de número recibido: " + e.getMessage());
        } finally {
            scanner.close();
        }

        System.out.println("Cliente terminado.");
    }
}
