#include <stdio.h>

int main() {
    int incoming, outgoing_rate, bucket_size, num_inputs, store = 0;

    printf("Enter bucket size: ");
    scanf("%d", &bucket_size);
    
    printf("Enter outgoing rate: ");
    scanf("%d", &outgoing_rate);
    
    printf("Enter number of inputs: ");
    scanf("%d", &num_inputs);
    printf("\n");

    // Process each input packet
    while (num_inputs > 0) {
        printf("Incoming packet size: ");
        scanf("%d", &incoming);

        // 1. Check if the bucket has enough space for the incoming packets
        if (incoming <= (bucket_size - store)) {
            store += incoming;
        } else {
            // 2. Handle bucket overflow (packet drop)
            int dropped = incoming - (bucket_size - store);
            printf("Dropped %d packets.\n", dropped);
            store = bucket_size;
        }

        // 3. Transmit packets at the constant outgoing rate (the "leak")
        store -= outgoing_rate;
        
        // The bucket cannot have negative packets
        if (store < 0) {
            store = 0;
        }

        printf("Packets left in buffer: %d out of %d\n\n", store, bucket_size);
        num_inputs--;
    }

    return 0;
}