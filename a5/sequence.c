#include "sequence.h"
#include <stdio.h>

const int SEQUENCE_MAXLEN = 1024;

struct sequence sequence_init(){
    return (struct sequence){0, SEQUENCE_MAXLEN, {0}};
}

int sequence_length(const struct sequence seq){
    return seq.len;
}

int sequence_item_at(const struct sequence seq, int pos){
    return seq.data[pos];
}

struct sequence sequence_insert_at(struct sequence seq, int pos, int val){
    struct sequence s = sequence_init();
    s.len = seq.len + 1;
    for (int i = 0; i < pos; i++)
        s.data[i] = seq.data[i];
    s.data[pos] = val;
    for (int i = pos; i < sequence_length(seq); i++)
        s.data[i+1] = seq.data[i];
    return s;
}

struct sequence sequence_remove_at(struct sequence seq, int pos){
    struct sequence s = sequence_init();
    s.len = seq.len - 1;
    for (int i = 0; i < pos; i++)
        s.data[i] = seq.data[i];
    for (int i = pos+1; i < sequence_length(seq); i++)
        s.data[i-1] = seq.data[i];
    return s;
}

bool sequence_equiv(const struct sequence seq1, const struct sequence seq2){
    if (sequence_length(seq1) != sequence_length(seq2))
        return false;
    for (int i = 0; i < sequence_length(seq1); i++){
        if (seq1.data[i] != seq2.data[i])
            return false;
    }
    return true;
}

void sequence_print(const struct sequence seq){
    if (sequence_length(seq) == 0)
        printf("[empty]\n");
    else{
        printf("[");
        for (int i = 0; i < sequence_length(seq) - 1; i++)
            printf("%d,", seq.data[i]);
        printf("%d]\n", seq.data[sequence_length(seq) - 1]);
    }
}

struct sequence sequence_append(struct sequence seq1, const struct sequence seq2){
    struct sequence s = sequence_init();
    s.len = seq1.len + seq2.len;
    for (int i = 0; i < sequence_length(seq1); i++)
        s.data[i] = seq1.data[i];
    for (int i = 0; i < sequence_length(seq2); i++)
        s.data[i + sequence_length(seq1)] = seq2.data[i];
    return s;
}

struct sequence sequence_remove_dups(struct sequence seq){
    struct sequence s = sequence_init();
    for (int i = 0; i < sequence_length(seq); i++){
        bool inD = false;
        for (int j = 0; j < s.len; j++){
            if (seq.data[i] == s.data[j])
                inD = true;
        }
        if (!inD){
            s.data[s.len] = seq.data[i];
            s.len++;
        }
    }
    return s;
}