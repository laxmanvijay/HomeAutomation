import os
import json
import boto3

iot_client = boto3.client('iot-data')

class InvalidHTTPMethodException(Exception):
    pass

def lambda_handler(event, context):
    try:
        if event.get('requestContext').get('http').get("method") == 'GET':
            raise InvalidHTTPMethodException()
        
        if event.get('requestContext').get('http').get("method") == 'POST':
            if not event.get('body'):
                raise Exception("Invalid body")

            print(event.get("body"))
            state = json.loads(event.get('body'))['state']
            topic = event.get('topic', 'device/led')

            state_ = 0
            if state == 1:
                state_ = 1
            elif state == 0:
                state_ = 0
            else:
                raise Exception("Invalid state")

            payload_obj = event.get('payload', {"state": state_})
            payload_str = json.dumps(payload_obj)   # must be bytes or string


            # qos is optional (0 or 1)
            resp = iot_client.publish(
                topic=topic,
                qos=0,
                payload=payload_str
            )
            # Note: publish returns an empty dict on success; errors throw exceptions
            return {
                "statusCode": 200,
                "body": json.dumps({"message": "published", "topic": topic})
            }
    except InvalidHTTPMethodException:
        return {
            "statusCode": 405,
            "body": json.dumps({"error": "Method not allowed"})
        }
    except Exception as e:
        return {
            "statusCode": 500,
            "body": json.dumps({"error": str(e)})
        }
