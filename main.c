#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "pb_encode.h"
#include "pb_decode.h"
#include "simple.pb.h"

/* ------------------- Encode Callback ------------------- */
bool samples_encode(pb_ostream_t *stream,
                    const pb_field_t *field,
                    void * const *arg)
{
    
    Sample *samples = (Sample*)(*arg);
    int count = samples[0].temperature; 

    for (int i = 0; i < count; i++)
    {
        if (!pb_encode_tag_for_field(stream, field))
            return false; 
        if (!pb_encode_submessage(stream, Sample_fields, &samples[i]))
            return false;
    }

    return true;
}

/* ------------------- Decode Callback ------------------- */
bool samples_decode(pb_istream_t *stream,
                    const pb_field_t *field,
                    void **arg)
{
    Sample s = Sample_init_zero;

    if (!pb_decode(stream, Sample_fields, &s))
        return false;

    printf("Decoded Sample: temperature=%d, humidity=%d\n",
           s.temperature, s.humidity);

    return true;
}

/* ------------------- MAIN ------------------- */
int main(void)
{
    uint8_t buffer[128];

    printf("---- ENCODE ----\n");

    Sample samples_array[3] = {
        {3, 0},   
        {25, 60},
        {26, 63}
    };

    Data data_encode = Data_init_zero;
    data_encode.samples.funcs.encode = samples_encode;
    data_encode.samples.arg = samples_array;

    pb_ostream_t ostream = pb_ostream_from_buffer(buffer, sizeof(buffer));

    if (!pb_encode(&ostream, Data_fields, &data_encode)) {
        printf("Encode failed\n");
        return 1;
    }

    size_t message_length = ostream.bytes_written;
    printf("Encoded size: %zu bytes\n", message_length);

    /* ---------------- DECODE ---------------- */
    printf("\n---- DECODE ----\n");

    Data data_decode = Data_init_zero;
    data_decode.samples.funcs.decode = samples_decode;

    pb_istream_t istream = pb_istream_from_buffer(buffer, message_length);

    if (!pb_decode(&istream, Data_fields, &data_decode)) {
        printf("Decode failed\n");
        return 1;
    }

    return 0;
}

/*
bool values_encode(pb_ostream_t *stream,
                   const pb_field_t *field,
                   void * const *arg)
{
    int32_t *values = (int32_t*)(*arg);

    int count = values[0];  

    for (int i = 1; i <= count; i++)
    {
        if (!pb_encode_tag_for_field(stream, field))
            return false;

        if (!pb_encode_varint(stream, values[i]))
            return false;
    }

    return true;
}


bool values_decode(pb_istream_t *stream,
                   const pb_field_t *field,
                   void **arg)
{
    int32_t value;

    if (!pb_decode_varint32(stream, &value))
        return false;

    printf("Decoded value: %d\n", value);

    return true;
}

struct pci
{
   Data *dataArr;
   uint16_t size;
};


int main(void)
{
    uint8_t buffer[128];

    printf("---- ENCODE ----\n");

    int32_t values = { 1,2,3,4};
    int32_t addresses = { 10,20,30,40};

    Data data_encode = Data_init_zero;

    data_encode.values.funcs.encode = values_encode;
    data_encode.values.arg = values_to_send;

    pb_ostream_t ostream =
        pb_ostream_from_buffer(buffer, sizeof(buffer));

    if (!pb_encode(&ostream, Data_fields, &data_encode))
    {
        printf("Encode failed\n");
        return 1;
    }

    size_t message_length = ostream.bytes_written;

    printf("Encoded size: %zu bytes\n", message_length);

    printf("\n---- DECODE ----\n");

    Data data_decode = Data_init_zero;

    data_decode.values.funcs.decode = values_decode;

    pb_istream_t istream =
        pb_istream_from_buffer(buffer, message_length);

    if (!pb_decode(&istream, Data_fields, &data_decode))
    {
        printf("Decode failed\n");
        return 1;
    }

    return 0;
}
*/
