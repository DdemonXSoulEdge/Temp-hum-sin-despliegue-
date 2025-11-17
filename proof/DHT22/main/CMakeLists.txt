idf_component_register(
    SRCS 
        "main.c"
        "dht22.c"
    INCLUDE_DIRS "."
    REQUIRES 
        driver
        mqtt
        esp_wifi
        esp_event
        nvs_flash
        esp_netif
)

# Cargar certificado como binario
target_add_binary_data(${COMPONENT_TARGET} "emqxsl_ca.crt" TEXT)
