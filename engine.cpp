#include <llama.h>
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <iterator>

int main(int argc, char **argv) {
    if (argc != 2) return 1;
    llama_backend_init();
    auto mp = llama_model_default_params();
    mp.n_gpu_layers = 0;
    auto *model = llama_model_load_from_file(argv[1], mp);
    if (!model) return 2;
    auto *vocab = llama_model_get_vocab(model);
    std::string prompt{std::istreambuf_iterator<char>(std::cin), {}};
    std::vector<llama_token> ids(2048);
    int n = llama_tokenize(vocab, prompt.data(), prompt.size(), ids.data(), ids.size(), true, true);
    if (n <= 0 || n > 1968) return 3;
    ids.resize(n);
    auto cp = llama_context_default_params();
    cp.n_ctx = 2048;
    cp.n_batch = 2048;
    cp.n_threads = cp.n_threads_batch = 2;
    auto *ctx = llama_init_from_model(model, cp);
    if (!ctx) return 4;
    auto *batch = llama_batch_ext_init(ctx);
    llama_pos pos = 0;
    std::vector<llama_token> out;
    for (int step = 0; step < 80; ++step) {
        llama_batch_ext_clear(batch);
        for (auto id : ids) {
            int k = llama_batch_ext_add_token(batch, 0, id);
            llama_batch_ext_set_pos(batch, k, &pos);
            ++pos;
        }
        llama_batch_ext_set_output_logits(batch, ids.size()-1, true);
        if (llama_process(ctx, LLAMA_PROCESS_TYPE_DECODE, batch)) return 5;
        auto *z = llama_get_logits_ith(ctx, -1);
        if (!z) return 6;
        llama_token next = std::max_element(z, z+llama_vocab_n_tokens(vocab))-z;
        if (llama_vocab_is_eog(vocab, next) || next == 2) break;
        out.push_back(next);
        ids.assign(1, next);
    }
    char buf[32768];
    int len = llama_detokenize(vocab, out.data(), out.size(), buf, sizeof(buf), true, false);
    if (len < 0) return 7;
    std::cout.write(buf, len);
    llama_batch_ext_free(batch);
    llama_free(ctx);
    llama_model_free(model);
    llama_backend_free();
}
