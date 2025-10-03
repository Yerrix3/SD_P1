
import java.io.*;
import java.net.*;

public class Servidor_Eco {

    public static void main(String[] args) {
        //El número de puerto esté pasado como argumento
        int puerto = 5000; // Puedes cambiar el puerto si lo necesitas

        // Iniciar el servidor
        try (ServerSocket servidor = new ServerSocket(puerto)) {
            System.out.println("Servidor iniciado en el puerto " + puerto);

            // Esperar a que el cliente se conecte
            try (Socket socket = servidor.accept()) {
                System.out.println("Cliente conectado: " + socket.getInetAddress());

                // Crear flujos de entrada y salida
                BufferedReader entrada = new BufferedReader(new InputStreamReader(socket.getInputStream()));
                PrintWriter salida = new PrintWriter(socket.getOutputStream(), true);

                // Leer el mensaje recibido del cliente
                String mensajeCliente = entrada.readLine();
                System.out.println("Mensaje recibido del cliente: " + mensajeCliente);

                // Responder con un mensaje
                String mensajeServidor = "Hola, ¿que tal?";
                salida.println(mensajeServidor);
                System.out.println("Mensaje enviado al cliente: " + mensajeServidor);
            }

        } catch (IOException e) {
            e.printStackTrace();
        }
    }
}
