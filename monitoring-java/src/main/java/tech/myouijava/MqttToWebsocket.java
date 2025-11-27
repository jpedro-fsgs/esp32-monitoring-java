package tech.myouijava;

import org.eclipse.paho.client.mqttv3.*;

public class MqttToWebsocket {

    public static void main(String[] args) throws Exception {

        WsServer ws = new WsServer();
        ws.start();

        MqttClient client = new MqttClient("tcp://localhost:1883", MqttClient.generateClientId());
        client.connect();

        client.subscribe("ESP32/#", (topic, msg) -> {
            String payload = new String(msg.getPayload());
            System.out.println("MQTT: " + topic + " = " + payload);
            // Envia para todos os WebSocket conectados
            ws.getConnections().forEach(conn ->
                    conn.send(topic + ":" + payload));
        });
    }
}

