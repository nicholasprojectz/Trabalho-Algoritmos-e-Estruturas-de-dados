Sistema de Gerenciamento de Vídeos e Sessões

Este é um projeto desenvolvido em C que simula um sistema de catálogo de vídeos organizados por categorias, além de gerenciar duas filas de exibição (Sessões) independentes. O projeto tem um forte foco no uso eficiente de estruturas de dados e no gerenciamento seguro de memória dinâmica.

Estruturas de Dados Utilizadas: 

Multilista (Lista de Listas): Utilizada para o catálogo principal. Há uma lista encadeada simples de Categorias, e cada categoria possui um ponteiro para a sua própria lista encadeada de Vídeos.

Filas (FIFO): Duas filas independentes gerenciam a ordem de exibição das sessões. Para garantir eficiência máxima na inserção (Complexidade O(1)), as filas utilizam uma estrutura de controle estática contendo ponteiros para o início e o fim.

Destaques Técnicos da Implementação: 

Encapsulamento de Referência: Os vídeos adicionados às sessões de exibição não têm seus nós originais alterados para não quebrar a Multilista. Em vez disso, a fila utiliza um nó estrutural (ItemFila) que guarda apenas um ponteiro indicativo para o vídeo original.

Prevenção de Dangling Pointers (Memory Safety): Para evitar vazamentos de memória e erros fatais (Segmentation Fault), ao excluir um vídeo do sistema, uma função de varredura limpa proativamente as referências desse vídeo nas filas de exibição antes que a memória seja liberada pelo free.

Funcionalidades do Sistema:

[x] Inserção e remoção dinâmica de categorias.

[x] Inserção de vídeos vinculados a uma categoria específica.

[x] Remoção de vídeos com limpeza automática de referências.

[x] Agendamento de vídeos em Sessões (Filas) paralelas.

[x] Consumo das sessões (desenfileirar e exibir o próximo vídeo).

[x] Exibição do catálogo completo e estado atual das filas.

Sistema de Referência Cruzada de Palavras

Este é um projeto desenvolvido em C que cria um índice otimizado para busca e contagem de palavras extraídas de um texto. O projeto tem um forte foco no uso eficiente de árvores binárias para reduzir drasticamente o número de comparações e no gerenciamento recursivo de estruturas dinâmicas.

Estruturas de Dados Utilizadas:

Lista Encadeada (Índice de Letras): Utilizada para o catálogo alfabético principal. Há uma lista encadeada simples contendo os caracteres iniciais, e cada letra possui um ponteiro para a raiz de sua própria árvore de palavras.

Árvore Binária de Pesquisa - ABP (Dicionário): Múltiplas árvores independentes gerenciam o armazenamento das palavras. Para garantir eficiência máxima na pesquisa (Complexidade média de busca O(log n)), as árvores mantêm as palavras inseridas de forma estritamente ordenada (menores à esquerda, maiores à direita).

Destaques Técnicos da Implementação:

Fragmentação do Espaço de Busca: O dicionário não armazena todas as palavras em uma única estrutura gigante. O sistema utiliza a lista encadeada como índice primário, o que permite acessar diretamente a árvore de uma letra específica e descartar todo o resto do alfabeto antes mesmo de iniciar a travessia na árvore.

Remoção Complexa com Preservação de Árvore: Ao excluir uma palavra do sistema que possui dois filhos (ramificações), a estrutura não é quebrada. Uma rotina de segurança busca proativamente o menor nó da subárvore direita para substituir a palavra removida, mantendo as regras matemáticas de ordenação da ABP intactas e liberando a memória com o free de forma segura.

Funcionalidades do Sistema:

[x] Processamento e tokenização automática do texto inicial.

[x] Inserção de palavras com incremento automático em caso de duplicatas.

[x] Remoção de palavras com reestruturação recursiva da árvore.

[x] Consulta individual de palavras e quantidade de ocorrências.

[x] Contagem do total de palavras únicas e volume total do texto.

[x] Exibição do catálogo completo em ordem alfabética e visualização estrutural (pré-ordem).
