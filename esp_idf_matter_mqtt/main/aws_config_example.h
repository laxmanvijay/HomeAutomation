#pragma once

static const char aws_root_ca_pem[] =
"-----BEGIN CERTIFICATE-----\n"
"rqXRfboQnoZsG4q5WTP468SQvvG5\n"
"-----END CERTIFICATE-----\n";

static const char device_cert_pem[] =
"-----BEGIN CERTIFICATE-----\n"
"-----END CERTIFICATE-----\n";

static const char device_private_key_pem[] =
"-----BEGIN RSA PRIVATE KEY-----\n"
"-----END RSA PRIVATE KEY-----\n";

/* AWS IoT endpoint and port */
#define AWS_IOT_ENDPOINT ""
#define AWS_IOT_PORT 8883

/* AWS IoT Thing Name */
#define AWS_THING_NAME "Motor"

#define WIFI_SSID ""
#define WIFI_PASSWORD ""