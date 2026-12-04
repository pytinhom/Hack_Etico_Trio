//entrada e  saida, inicio do codigo 67676767
#include <stdio.h>
//me da poder para manipular o textos, como comparar ele 100%, E (SER UM CLT TOTALMENTE ATIVO SEM DIREITO A FALTAS)
#include <string.h>
//uma base util caso eu queira utilisar rand, ou system
#include <stdlib.h>


//typedef= deixa vc criar dados personalisados como agrupar 3 variaveis
//(em minha opiniao muita frescura pois no outro trabalho rodou sem kkkkkk,  mais questao de qualidade)
typedef struct {
    int conectado;
    int tentativas;
    int fase_concluida;
} EstadoJogo;

 //come�a as fun�oes aqui
void exibirBanner() {
    printf("\033[32m=================================================\n");
    printf("   TERMINAL DE INVESTIGACAO - MISSAO PORTAS      \n");
    printf("=================================================\033[0m\n");
    printf("Objetivo: Descubra a porta vulneravel de 10.0.0.5, entre e desative o nucleo.\n");
    printf("Cuidado: Tentar conectar na porta errada dispara o alarme (-1 vida)!\n");
    printf("Digite 'ajuda' para ver os comandos.\n\n");
}

void exibirAjuda() {
    printf("\nComandos disponiveis:\n");
    printf("  escanear               - Procura servidores na rede\n");
    printf("  portas [IP]            - Lista as portas de rede do servidor\n");
    printf("  conectar [IP] [PORTA]  - Conecta usando uma porta (ex: conectar 10.0.0.5 80)\n");
    printf("  listar                 - Mostra os arquivos da pasta atual\n");
    printf("  ler [arquivo]          - Abre um arquivo (ex: ler bilhete.txt)\n");
    printf("  desativar [senha]      - Finaliza a missao com o codigo\n");
    printf("  sair                   - Fecha o jogo\n\n");
}

void exibirPrompt(EstadoJogo jogo) {
    if (jogo.conectado == 0) {
        printf("\033[32mlocal@pc [Vidas: %d]:~$\033[0m ", jogo.tentativas);
    } else {
        printf("\033[31minvasor@10.0.0.5 [Vidas: %d]:~#\033[0m ", jogo.tentativas);
    }
}

void lerComando(char *buffer, int tamanho) {
    fgets(buffer, tamanho, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
}

void cmdEscanear() {
    printf("Escaneando sub-rede...\n");
    printf("[!] Alvo encontrado: 10.0.0.5 (Use 'portas 10.0.0.5' para analisar)\n\n");
}

void cmdVerificarPortas(const char *ip) {
    if (strcmp(ip, "10.0.0.5") == 0) {
        printf("\nIniciando varredura de portas em 10.0.0.5...\n");
        printf("PORTA     SERVICO      ESTADO\n");
        printf("22/tcp    SSH          \033[31mFECHADA (Firewall)\033[0m\n");
        printf("80/tcp    HTTP         \033[33mFILTRADA (Bloqueada)\033[0m\n");
        printf("443/tcp   HTTPS        \033[31mFECHADA (Firewall)\033[0m\n");
        printf("8080/tcp  HTTP-ALT     \033[32mABERTA (Vulneravel)\033[0m\n\n");
    } else {
        printf("Erro: Host '%s' inacessivel ou nao encontrado.\n\n", ip);
    }
}

void cmdConectar(const char *argumentos, EstadoJogo *jogo) {
    if (jogo->conectado == 1) {
        printf("Voce ja esta conectado ao servidor.\n\n");
        return;
    }

    if (strcmp(argumentos, "10.0.0.5 8080") == 0) {
        jogo->conectado = 1;
        printf("\033[32m[SUCESSO] Conexao estabelecida pela porta vulneravel 8080!\033[0m\n\n");
    }
    else if (strncmp(argumentos, "10.0.0.5", 8) == 0) {
        jogo->tentativas--;
        printf("\033[31m[BLOQUEADO] Essa porta esta fechada ou nao foi especificada! O firewall detectou sua tentativa.\033[0m\n\n");
    }
    else {
        printf("Uso incorreto ou IP invalido. Tente: conectar [IP] [PORTA]\n\n");
    }
}

void cmdListar(EstadoJogo jogo) {
    if (jogo.conectado == 0) {
        printf("Pasta local vazia.\n\n");
    } else {
        printf("Arquivos em 10.0.0.5:\n");
        printf("  - bilhete.txt\n");
        printf("  - nucleo.sys\n\n");
    }
}

void cmdLerArquivo(EstadoJogo jogo, const char *nomeArquivo) {
    if (jogo.conectado == 0) {
        printf("Erro: Conecte-se ao servidor primeiro.\n\n");
        return;
    }

    if (strcmp(nomeArquivo, "bilhete.txt") == 0) {
        printf("\n--- bilhete.txt ---\n");
        printf("Nota: A senha do nucleo e o ano de lancamento da linguagem C .\n");
        printf("-------------------\n\n");
    } else if (strcmp(nomeArquivo, "nucleo.sys") == 0) {
        printf("\n--- nucleo.sys ---\n");
        printf("Sistema ativo. Use 'desativar [senha]' para desligar.\n");
        printf("------------------\n\n");
    } else {
        printf("Arquivo '%s' nao encontrado.\n\n", nomeArquivo);
    }
}

void cmdDesativar(EstadoJogo *jogo, const char *senhaDigitada) {
    if (jogo->conectado == 0) {
        printf("Voce precisa estar conectado ao servidor alvo!\n\n");
        return;
    }

    if (strcmp(senhaDigitada, "1972") == 0) {
        printf("\n\033[32m[VITORIA] Nucleo desativado com sucesso! Missao cumprida!\033[0m\n");
        jogo->fase_concluida = 1;
    } else {
        jogo->tentativas--;
        printf("\033[31m[ERRO] Senha incorreta! O sistema detectou atividade suspeita.\033[0m\n\n");
    }
}
//termina aqui kkkk
int main() {
    char comando[60];
    EstadoJogo jogo = {0, 3, 0};

    exibirBanner();

    while (!jogo.fase_concluida && jogo.tentativas > 0) {
        exibirPrompt(jogo);
        lerComando(comando, sizeof(comando));

        if (strcmp(comando, "ajuda") == 0) {
            exibirAjuda();
        }
        else if (strcmp(comando, "escanear") == 0) {
            cmdEscanear();
        }
        else if (strncmp(comando, "portas ", 7) == 0) {
            cmdVerificarPortas(comando + 7);
        }
        else if (strncmp(comando, "conectar ", 9) == 0) {
            cmdConectar(comando + 9, &jogo);
        }
        else if (strcmp(comando, "listar") == 0) {
            cmdListar(jogo);
        }
        else if (strncmp(comando, "ler ", 4) == 0) {
            cmdLerArquivo(jogo, comando + 4);
        }
        else if (strncmp(comando, "desativar ", 10) == 0) {
            cmdDesativar(&jogo, comando + 10);
        }
        else if (strcmp(comando, "sair") == 0) {
            printf("Encerrando terminal...\n");
            break;
        }
        else {
            printf("Comando invalido. Digite 'ajuda'.\n\n");
        }
    }

    if (jogo.tentativas <= 0) {
        printf("\n\033[31m[GAME OVER] Alarme disparado! Seu IP foi rastreado e bloqueado!\033[0m\n");
    }

    return 0;
}
