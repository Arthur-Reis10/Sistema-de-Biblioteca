#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>


struct Usuario{
    int ID;
    char Nome[30];
    char Endereco[60];
    char Telefone[20];
};
typedef struct Usuario Usuario; //redefinimos tipo struct Usuario como Usuario 

struct Livros{
    int ID;
    char Titulo[100];
    int n_Autores;
    char Autores[10][50];
    int Ano;
    int Edicao;
    char Editora[40];
};
typedef struct Livros Livro;

struct Reserva{
    char data_inicio[11];
    char data_final[11];
    int id_usuario;
    int id_livro;
};
typedef struct Reserva Reserva;

void Cadastra_Usuario(Usuario* Usuarios, int t)
{
    int i = t - 1;
    printf("---Cadastro de Usuário---");
    Usuarios[i].ID = t;
    printf("\nQual o seu nome: ");
    scanf(" %[^\n]", Usuarios[i].Nome);
    getchar();
    printf("Seu endereço: ");
    scanf(" %[^\n]", Usuarios[i].Endereco);
    getchar();
    printf("Seu Telefone: ");
    scanf(" %[^\n]", Usuarios[i].Telefone);

}

void Listar(Usuario* Usuarios, int t)
{
    if(t > 0)
    {
    printf("\n----Lista de Usuários----\n");
    for(int i = 0; i < t; i++)
    {
        printf("\nID: %d", Usuarios[i].ID);
        printf("\nNome: %s", Usuarios[i].Nome);
        printf("\nEndereço: %s", Usuarios[i].Endereco);
        printf("\nTelefone: %s", Usuarios[i].Telefone);
        printf("\n");
    }
    }   
    else
        printf("\n*VAZIO*");

    printf("\n");
}

Usuario* Aloca_Memoria(Usuario* Usuarios, int t)
{
    if (t > 10) {
        printf("Limite de 10 usuários atingido!\n");
        return Usuarios;
    }

    Usuario* temp = realloc(Usuarios, (t + 1) * sizeof(Usuario));
    if (temp == NULL) {
        printf("Erro de alocação de memória!\n");
        return Usuarios;
    }
    Usuarios = temp;
    t++;
    Cadastra_Usuario(Usuarios, t); 
    return Usuarios;
}

Usuario* Remove_Usuarios(Usuario *Usuarios, int *t)
{
    int ID, y;
    Listar(Usuarios, *t); // Lista de Usuários
    Remover:
    printf("\nQuem você deseja remover(Digite o ID): ");
    scanf("%d", &ID);
   for (int i = 0; i < *t; i++) {
    if (Usuarios[i].ID == ID) {
        printf("Você está removendo:\nID = %d\nNome: %s\nEndereco: %s\nTelefone: %s\nTem certeza?\n(0) Não\n(1) Sim\n> ",
               Usuarios[i].ID, Usuarios[i].Nome, Usuarios[i].Endereco, Usuarios[i].Telefone);
        scanf("%d", &y);
        if (!y) goto Remover;

        // Remove deslocando os elementos à esquerda
        for (int j = i; j < *t - 1; j++) {
            Usuarios[j] = Usuarios[j + 1];
        }

        (*t)--;

        for (int j = 0; j < *t; j++) {
            Usuarios[j].ID = j + 1;
        }

        Usuarios = realloc(Usuarios, (*t) * sizeof(Usuario));
        printf("\n----Removido com Sucesso----\n");
        return Usuarios;
    }
}
return Usuarios;
}

void Altera_Usuarios(Usuario *Usuarios, int t){
    int ID, x, y=0;
    altera_usuario:
    Listar(Usuarios, t);
    printf("\nQual usuário você quer alterar(Use o ID):");
    scanf("%d", &ID);
    for(int i = 0; i < t; i++)
    {
        if(Usuarios[i].ID == ID)
        {
            x = i;
            break;
        }
    }
    while(y != 5)
    {
        printf("\nO que voce quer alterar?\n(1) Nome\n(2) Endereço\n(3) Telefone\n(4) Voltar\n(5) Sair\n>");
        scanf("%d", &y);
        if(y == 1)
        {
            printf("Digite o novo Nome do usuário: ");
            scanf(" %[^\n]", Usuarios[x].Nome);
        }else if(y == 2)
        {
            printf("Digite o novo Endereço do usuário: ");
            scanf(" %[^\n]", Usuarios[x].Endereco);
        }else if(y == 3)
        {
            printf("Digite o novo Telefone do Usuário: ");
            scanf(" %[^\n]", Usuarios[x].Telefone);
        }else if(y == 4){
            goto altera_usuario;
        }
        else{
            break;
        }
    }
    

}

void Cadastra_Livro(Livro* Livros, int t)
{
    int i = t - 1, num;
    printf("\n---Cadastro de Livro---");
    Livros[i].ID = t;
    printf("\nQual o Título do Livro: ");
    scanf(" %[^\n]", Livros[i].Titulo);
    autores:
    printf("\nQuantos autores são(Maximo: 10):");
    scanf("%d", &num);
    Livros[i].n_Autores = num;
    if(num > 10)
    {
        printf("\n----Numero de Autores inválido----\n");
        goto autores;
    }
    for(int j = 0; j < num; j++)
    {
        printf("\nQual(is) é(são) o(s) Autor(es) do Livro: ");
        printf("\n%d° Autor: ", j + 1);
        scanf(" %[^\n]", Livros[i].Autores[j]);
        getchar();
    }
    printf("\nAno de Publicação: ");
    scanf("%d", &Livros[i].Ano);
    printf("Edição do Livro: ");
    scanf("%d", &Livros[i].Edicao);
    printf("Qual é a Editora: ");
    scanf(" %[^\n]", Livros[i].Editora);

}

Livro* Aloca_Memoria_Livros(Livro* Livros, int* t)
{
    if(*t > 20){
        printf("Limite de 20 livros atingido!\n");
        return Livros;
    }
    Livro* temp = realloc(Livros, ((*t) + 1) * sizeof(Livro));
    if(temp == NULL)
    {
        printf("Erro de alocação de memória!\n");
        return Livros;
    }
    Livros = temp;
    (*t)++;
    Cadastra_Livro(Livros, *t);
    return Livros;
}

void Lista_Livros(Livro* Livros, int t, int i)
{
    if(t > 0)
    {
    printf("\n----Lista de Livros----");
    for(; i < t; i++)
    {
        printf("\nID: %d", Livros[i].ID);
        printf("\nTítulo: %s", Livros[i].Titulo);
        for(int j = 0; j < Livros[i].n_Autores; j++)
            printf("\nAutores: %s", Livros[i].Autores[j]);
        printf("\nAno de Publicação: %d", Livros[i].Ano);
        printf("\nEdição do Livro: %d", Livros[i].Edicao);
        printf("\nEditora: %s", Livros[i].Editora);
        printf("\n");
    }
    }   
    else
        printf("\n*VAZIO*");

    printf("\n");
}

Livro* Remove_Livros(Livro* Livros, int* t)
{
    int ID, y, encontrado = 0;
    Lista_Livros(Livros, *t, 0);

remover:
    printf("\nQual livro você deseja remover (Digite o ID): ");
    scanf("%d", &ID);

    for (int i = 0; i < *t; i++)
    {
        if (Livros[i].ID == ID)
        {
            printf("\nVocê está removendo:\n");
            printf("ID: %d\nTítulo: %s\n", Livros[i].ID, Livros[i].Titulo);
            printf("Tem certeza?\n(0) Não\n(1) Sim\n> ");
            scanf("%d", &y);

            if (!y)
                goto remover;

            for (int j = i; j < *t - 1; j++)
            {
                Livros[j] = Livros[j + 1];
            }

            (*t)--;

            for (int j = 0; j < *t; j++)
                Livros[j].ID = j + 1;

            // Realloc para liberar espaço
            Livros = realloc(Livros, (*t) * sizeof(Livro));

            printf("\n----Removido com Sucesso----\n");
            encontrado = 1;
            break;
        }
    }

    if (!encontrado)
    {
        printf("\nLivro com ID %d não encontrado.\n", ID);
        goto remover;
    }

    return Livros;
}


void Altera_Livros(Livro* Livros, int t)
{
    int ID, x, y;
    altera_livro:
    Lista_Livros(Livros, t, 0);
    printf("Qual livro você quer alterar(Digite o ID): ");
    scanf("%d", &ID);
    for(int i = 0; i < t;i++)
    {
        if(Livros[i].ID == ID)
        {
            x = i;
            break;
        }

    }
    while(y != 7)
    {
        printf("\nO que você quer alterar?\n(1) Título\n(2) Autores\n(3) Ano de Publicação\n(4) Edição do Livro\n(5) Editora do livro\n(6) Voltar\n(7) Sair\n>");
        scanf("%d", &y);
        switch(y)
        {
        case 1:
            printf("\nDigite o novo título do livro %s: ", Livros[x].Titulo);
            scanf(" %[^\n]", Livros[x].Titulo);
        break;
        case 2:
            printf("\nQual autor você quer alterar?");
            for(int i = 0; i < Livros[x].n_Autores; i++)
            {
                printf("\n%d° Autor: %s", i + 1, Livros[x].Autores[i]);
            }
            printf("\nDigite o número do autor acima: ");
            int a;
            scanf("%d", &a);
            printf("\nDigite o novo autor desejado para substituir\n %d° Autor: %s\n Novo autor:", a, Livros[x].Autores[a-1]);
            scanf(" %[^\n]", Livros[x].Autores[a-1]);
        break;
        case 3:
            printf("\nDigite o novo Ano de publicação: ");
            scanf("%d", &Livros[x].Ano);
        break;
        case 4:
            printf("Digite a nova Edição do Livro: ");
            scanf("%d", &Livros[x].Edicao);
        break;
        case 5:
            printf("Digite a nova Editora(%s): ", Livros[x].Editora);
            scanf(" %[^\n]", Livros[x].Editora);
        break;
        case 6:
            goto altera_livro;
        break;
        case 7:

        break;
        default:
            printf("Número inválido");
            break;
        }
    }
}

Reserva* Cadastrar_reserva(Reserva *Reservas,int *tam_reservas){
    (*tam_reservas)++;
    if(*tam_reservas>20)
        printf("Numero maximo de reservas atingidas.\n");
    else{
        Reservas=realloc(Reservas,(*tam_reservas)*sizeof(Reserva));
        printf("---Cadastro de Reserva---");
        printf("\nQual a data de inicio: ");
        scanf(" %[^\n]", Reservas[*tam_reservas-1].data_inicio);
        getchar();
        printf("Qual a data final: ");
        scanf(" %[^\n]", Reservas[*tam_reservas-1].data_final);
        getchar();
        printf("ID do Usuario: ");
        scanf(" %d", &Reservas[*tam_reservas-1].id_usuario);
        getchar();
        printf("ID do Livro: ");
        scanf(" %d", &Reservas[*tam_reservas-1].id_livro);
        printf("Reserva Cadastrada!\n");
    }
    return Reservas;
}

void Listar_reserva(Reserva* Reservas, int tam_reservas){
    if(tam_reservas>0){    
        printf("\n----Lista de Reservas----\n\n");
        for(int i=0;i<tam_reservas;i++){
            printf("ID do usuario: %d\n",Reservas[i].id_usuario);
            printf("ID do livro: %d\n",Reservas[i].id_livro);
            printf("Data de inicio: %s\n",Reservas[i].data_inicio);
            printf("Data final: %s\n",Reservas[i].data_final);
            printf("\n");
        }
    }
    else 
        printf("\n*VAZIO*");

    printf("\n");
}

Reserva* Excluir_Reserva(Reserva *Reservas,int *tam_reservas){
    int id_u,id_li,existe=0;
    Listar_reserva(Reservas,*tam_reservas);
    printf("Digite o id do usuario que quer excluir a reserva: ");
    scanf("%d",&id_u);
    printf("Digite o id do livro que quer excluir a reserva: ");
    scanf("%d",&id_li);
    for(int i=0;i<*tam_reservas;i++){
        if(Reservas[i].id_usuario==id_u && Reservas[i].id_livro==id_li){
            printf("\nReserva excluida!\n");
            printf("Data de inicio: %s\n",Reservas[i].data_inicio);
            printf("Data final: %s\n",Reservas[i].data_final);
            printf("ID do Usuario: %d\n",Reservas[i].id_usuario);
            printf("ID do Livro: %d\n",Reservas[i].id_livro);
            for(int j=i;j<*tam_reservas-1;j++){
                Reservas[j]=Reservas[j+1];
            }
            existe=1;
        }
    }
    if(existe==0)
        printf("Reserva nao encontrada.\n");
    else{
        (*tam_reservas)--;
        Reservas=realloc(Reservas,(*tam_reservas)*sizeof(Reserva));
    }
    return Reservas;
}

Reserva* Altera_Reserva(Reserva *Reservas, int tam_reservas){
    int id_u,id_li,A=0,existe=0;
    Listar_reserva(Reservas,tam_reservas);
    printf("\nQual reserva voce deseja alterar?\n");
    printf("Digite o id do usuario: ");
    scanf("%d",&id_u);
    printf("Digite o id do livro: ");
    scanf("%d",&id_li);
    for(int i=0;i<tam_reservas;i++){
        if(Reservas[i].id_usuario==id_u && Reservas[i].id_livro==id_li){
            while(A!=5)
            {
                printf("\nO que voce que alterar?\n");
                printf("(1) Data inicial\n(2) Data final\n(3) Usuario\n(4) Livro\n(5) Sair\n");
                scanf("%d",&A);
                if(A==1){
                    char data_in[16];
                    printf("Digite a nova data inicial: ");
                    scanf(" %[^\n]",data_in);
                    strcpy(Reservas[i].data_inicio,data_in);
                }
                else if(A==2){
                    char data_fin[16];
                    printf("Digite a nova data final: ");
                    scanf(" %[^\n]",data_fin);
                    strcpy(Reservas[i].data_final,data_fin);
                }
                else if(A==3){
                    int id_u;
                    printf("Digite o novo ID de usuario: ");
                    scanf("%d",&id_u);
                    Reservas[i].id_usuario=id_u;
                }
                else if(A==4){
                    int id_li;
                    printf("Digite o novo ID de livro: ");
                    scanf("%d",&id_li);
                    Reservas[i].id_livro=id_li;
                }
                else if(A==5)
                    break;
            }
           existe=1;
        }
    }
    if(existe==0)
        printf("\nNao existe essa reserva!\n");
    return Reservas;
}
int main()
{
    int x = 0, y, t_usuarios = 0, t_livros = 0, *t, t_reservas=0;
    Usuario *Usuarios =  NULL;
    Livro *Livros = NULL;
    Reserva *Reservas = NULL;
    
    t = &t_livros;
    while(x != 5)
    {
        printf("\n----MENU----\nBem vindo a Biblioteca do CEFET-MG! O que deseja?\n(1) Usuário\n(2) Livro\n(3) Reserva\n(4) Relatórios\n(5) Sair\nEscolha uma opção:");
        scanf("%d", &x);
        switch(x)
        {
            case 1: // Usuarios
                printf("O que você deseja?\n(1) Cadastrar usuários\n(2) Lista de Usuários\n(3) Remover Usuarios\n(4) Alterar Usuário\n(5) Voltar\n>");
                scanf("%d", &y);
                if(y == 1)
                {
                    if(t_usuarios < 10)
                    {
                        Usuarios = Aloca_Memoria(Usuarios, t_usuarios); // Aloca Memória e vai para Cadastro
                        t_usuarios++;
                    }else
                    printf("Limite de 10 usuários atingido!\n");
                }else if(y == 2)
                    goto relatorios_usuarios; //Vai para Relatórios ver a lista de Usuários
                else if(y == 3)
                {
                    if(t_usuarios > 0)
                    {
                        Usuarios = Remove_Usuarios(Usuarios, &t_usuarios);
                        
                    }else
                        goto relatorios_usuarios;
                    
                }
                else if(y == 4)
                    Altera_Usuarios(Usuarios, t_usuarios);
                else
                {
                    continue; //VOLTAR
                }
            break;
            case 2: // Livro
                printf("O que você deseja?\n(1) Cadastrar Livro\n(2) Lista de Livros\n(3) Remover Livros\n(4) Alterar Livros\n(5) Voltar\n>");
                scanf("%d", &y);
                if(y == 1)
                {
                    if(t_livros < 20)
                    {
                        Livros = Aloca_Memoria_Livros(Livros, &t_livros); //Aloca Memória e Vai para cadastro
                    }else
                    printf("Limite de 20 livros atingido!");
                }else if(y == 2)
                    goto relatorios_livros; //Vai para Relatórios ver a lista de livros
                else if(y == 3)
                {
                    if(t_livros)
                        Livros = Remove_Livros(Livros, &t_livros);  
                    else
                        goto relatorios_livros; 
                }
                else if(y == 4)
                    Altera_Livros(Livros, t_livros);
            break;
            case 3: // Reserva
                printf("O que você deseja?\n(1) Fazer uma reserva\n(2) Consultar reservas\n(3) Remover uma reserva\n(4) Alterar uma reserva\n(5) Voltar\n>");
                scanf("%d",&y);
                if(y==1){
                    Reservas=Cadastrar_reserva(Reservas,&t_reservas);
                }
                else if(y==2){
                    Listar_reserva(Reservas,t_reservas);
                }
                else if(y==3){
                    Reservas=Excluir_Reserva(Reservas,&t_reservas);
                }
                else if(y==4){
                    Reservas=Altera_Reserva(Reservas,t_reservas);
                }
            break;
            case 4: // Relatórios
                printf("O que você deseja?\n(1) Lista de Usuários\n(2) Lista de Livros\n(3) Lista de usuários com reserva\n>");
                scanf("%d", &y);
                if(y == 1)
                {
                    relatorios_usuarios:
                    Listar(Usuarios, t_usuarios);
                }else if(y == 2)
                {
                    relatorios_livros:
                    Lista_Livros(Livros, t_livros, 0);
                }
                else if(y==3)
                {
                    Listar_reserva(Reservas,t_reservas);
                }
                
            break;
            case 5: // Sair
            break;
            default:
            break;
        }

    }
    return 0;
}