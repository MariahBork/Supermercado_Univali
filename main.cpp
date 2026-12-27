//Aluno(a): Mariah Theodora Gondim Bork
//Disciplina: Algoritmos e Programação II
//Professor: Eduardo Poffo Medeiros Dias
//Atividade: Supermercado em C++
//Data de entrega: 23/04/2025

#include <iostream>
#include <string>
#include <fstream> //arquivos.txt
#include <ctime> //dia/mês/ano
using namespace std;

//variáveis pré-definidas
#define MAX_PRODUTOS 1000
#define MAX_SETORES 15
#define MAX_COMPRAS 1000
#define NOME_USUARIO "Mariah"
#define SENHA_USUARIO "Poffito"

//VOIDS (todos os voids utilizados)
void loginUsuario();
void menuInicial();
void menuSaida();
void menuVenda();
void menuSetores();
void menuCadastro();
void cadastrarProduto();
void excluirProduto();
void cadastrarSetor();
void excluirSetor();
void salvarProdutos();
void lerProdutos();
void salvarSetores();
void lerSetores();
void adicionarAoCarrinho(string setorAtual);
void listarProdutosDoSetorPorNome(string setorAtual);
void finalizarCompra();
void listarProdutosDoSetor(int opcaoSetor);
void salvarCompras();
void lerCompras();

//STRUCTS (Produto, Setor, CarrinhoItem e Compra)
struct Produto {
    string nome;
    string setor;
    float quantidade;
    float preço;
    int vendidos;
};

struct Setor {
    string nome;
};

struct CarrinhoItem {
    string nome;
    float preço;
    float quantidade;
};

struct Compra {
    string data;
    float total;
    int formaPagamento;
    int parcelas;
};

//VETORES GLOBAIS (com variáveis pré-determinadas)
Produto produtos[MAX_PRODUTOS];
Setor setores[MAX_SETORES];
CarrinhoItem carrinho[MAX_PRODUTOS];
Compra historicoCompras[MAX_COMPRAS];
int totalCarrinho = 0, totalProdutos = 0, totalSetores = 0, totalCompras = 0;

//USUÁRIO (login, acesso pré-determinado)
void loginUsuario() {
    string nU, sU;
    cout << "Para entrar no mercado, favor preencher as informações de acesso abaixo" << endl;
    cout << "Nome: ";
    cin >> nU;
    cout << "🔐 : ";
    cin >> sU;
    
    if(nU == NOME_USUARIO && sU == SENHA_USUARIO) {
        menuInicial(); //vai pro 
    } else {
        cout << "LOGIN INVÁLIDO, favor preenchê-lo novamente!" << endl << endl;
        loginUsuario(); //volta
    }
}

//MENU INICIAL
void menuInicial() {
    int respostaMI;
    cout << endl;
    cout << "Informe o que você deseja acessar abaixo:" << endl;
    cout << "(1) Venda" << endl;
    cout << "(2) Cadastro" << endl << endl;
    cin >> respostaMI;
    
    if(respostaMI == 1) {
       menuVenda(); //vai para esse
    } else if(respostaMI == 2) {
       menuCadastro(); //vai para esse
    } else {
        cout << "VALOR INVÁLIDO, favor preenchê-lo novamente!";
        menuInicial(); //volta
    }
}

//VENDAS
void menuVenda() {
    int respostaMV;
    cout << endl;
    cout << "POFFO MARKET" << endl << endl;
    cout << "Bem-Vindo(a) ao Poffo Market!" << endl;
    cout << "Um Supermercado que tem tudo que você precisa!" << endl;
    cout << "Desde carnes, produtos de limpeza, cadernos e até coisinhas para o seu pet, o Poffo Market é o supermercado ideal para você!" << endl << endl;
    cout << "Informe:" << endl;
    cout << "(1) BORA ENCHER O CARRINHO! (comprar)" << endl;
    cout << "(2) Puts, vou deixar pra depois (sair)" << endl;
    cin >> respostaMV;
    
    if(respostaMV == 1) {
       menuSetores(); //vai pra esse
    } else if(respostaMV == 2) {
       menuSaida(); //sair
    } else {
       cout << "VALOR INVÁLIDO, favor preenchê-lo novamente!";
       menuVenda(); //volta
    }
}

//SETORES
void menuSetores() {
    int opcao;
    cout << "SETORES DISPONÍVEIS:" << endl;
    cout << "(1) 🥦  Hortifruti" << endl;
    cout << "(2) 🥩  Açougue" << endl;
    cout << "(3) 🧀  Frios" << endl;
    cout << "(4) 🥫  Mercearia" << endl;
    cout << "(5) 🥖  Padaria" << endl;
    cout << "(6) 🍹  Bebidas" << endl;
    cout << "(7) 🧼  Higiene" << endl;
    cout << "(8) 🍴️️  Utensílios" << endl;
    cout << "(9) ✏️  Papelaria" << endl;
    cout << "(10) 🦴  PetShop" << endl << endl;
    cout << "Escolha o setor: ";
    cin >> opcao;

    if(opcao >= 1 && opcao <= 10) {
        listarProdutosDoSetor(opcao); //vai para a opção inserida
    } else {
        cout << "Opção inválida!" << endl;
        menuSetores(); //volta
    }
}

//PRODUTOS
void listarProdutosDoSetor(int opcaoSetor) { //de acordo com a opção escolhida
    string setorEscolhido;
    switch(opcaoSetor) { //opções (casos) de acordo com o número informado
        case 1: setorEscolhido = "Hortifruti"; break;
        case 2: setorEscolhido = "Açougue"; break;
        case 3: setorEscolhido = "Frios"; break;
        case 4: setorEscolhido = "Mercearia"; break;
        case 5: setorEscolhido = "Padaria"; break;
        case 6: setorEscolhido = "Bebidas"; break;
        case 7: setorEscolhido = "Higiene"; break;
        case 8: setorEscolhido = "Utensílios"; break;
        case 9: setorEscolhido = "Papelaria"; break;
        case 10: setorEscolhido = "PetShop"; break;
    }

    cout << "Produtos disponíveis no setor " << setorEscolhido << ":" << endl;
    bool encontrou = false;
    for(int i = 0; i < totalProdutos; i++) {
        if(produtos[i].setor == setorEscolhido) {
            cout << "- " << produtos[i].nome << " | R$" << produtos[i].preço << " | Qtd: " << produtos[i].quantidade << endl;
            encontrou = true;
        }
    }

    if(!encontrou) {
        cout << "Nenhum produto encontrado neste setor." << endl;
        menuSetores();
    }

    adicionarAoCarrinho(setorEscolhido);
}

//CARRINHO
void adicionarAoCarrinho(string setorAtual) {
    string nomeProduto;
    int quantidade;

    cout << "Nome do produto: ";
    cin.ignore();
    getline(cin, nomeProduto);
    cout << "Quantidade: ";
    cin >> quantidade;

    bool encontrou = false;
    for(int i = 0; i < totalProdutos; i++) {//checar
        if(produtos[i].nome == nomeProduto && produtos[i].setor == setorAtual) {
            encontrou = true;
            if(produtos[i].quantidade >= quantidade) {
                carrinho[totalCarrinho].nome = nomeProduto;
                carrinho[totalCarrinho].quantidade = quantidade;
                carrinho[totalCarrinho].preço = produtos[i].preço;
                produtos[i].quantidade -= quantidade; //diminuir
                produtos[i].vendidos += quantidade; //aumentar
                totalCarrinho++;
                cout << "Produto adicionado ao carrinho!" << endl;
            } else {
                cout << "Quantidade indisponível!" << endl;
            }
            break;
        }
    }

    if(!encontrou) {//se não
        cout << "Produto não encontrado!" << endl;
    }

    int opcao;
    cout << "\nGostaria de continuar comprando?\n(1) Sim\n(2) Não" << endl;
    cin >> opcao;

    if(opcao == 1) {
        cout << "\nDeseja continuar no mesmo setor?\n(1) Sim\n(2) Não" << endl;
        cin >> opcao;

        if(opcao == 1) {
            listarProdutosDoSetorPorNome(setorAtual);
        } else {
            menuSetores();
        }
    } else {
        finalizarCompra();
    }
}

void listarProdutosDoSetorPorNome(string setorAtual) {
    cout << "\nProdutos disponíveis no setor " << setorAtual << ":\n";
    for(int i = 0; i < totalProdutos; i++) {
        if(produtos[i].setor == setorAtual) {//se algum produto do setor estiver no setor escolhido
            cout << "- " << produtos[i].nome << " | R$" << produtos[i].preço << " | Qtd: " << produtos[i].quantidade << endl;
        }
    }

    adicionarAoCarrinho(setorAtual);
}

//PAGAMENTO
void finalizarCompra() {
    if(totalCarrinho == 0) {
        cout << "Seu carrinho está vazio!" << endl;
        menuVenda();
    }

    float total = 0;
    cout << "\nSeu Carrinho:\n";
    for(int i = 0; i < totalCarrinho; i++) {
        float subtotal = carrinho[i].preço * carrinho[i].quantidade;
        total += subtotal;
        cout << "- " << carrinho[i].nome << " | Qtd: " << carrinho[i].quantidade
             << " | Preço: R$" << carrinho[i].preço << " | Subtotal: R$" << subtotal << endl;
    }

    int formaPagamento; //vai escolher a forma de pagamento que desejar
    cout << "\nForma de pagamento:\n(1) À vista (5% desconto)\n(2) Parcelado\n(3) Cancelar e sair\n";
    cin >> formaPagamento;

    if(formaPagamento == 3) {
        menuSaida();//sair
    }

    int parcelas = 0;
    if(formaPagamento == 1) {
        total *= 0.95;
        cout << "\nTotal com 5% de desconto: R$" << total << endl;
    } else {
        cout << "\nNúmero de parcelas: ";
        cin >> parcelas;

        if(parcelas <= 3) {
            cout << "\nSem juros. Total: R$" << total << " em " << parcelas
                 << "x de R$" << (total / parcelas) << endl;
        } else {
            float totalComJuros = total * 1.10;
            cout << "\nCom juros de 10%. Total: R$" << totalComJuros << " em " << parcelas
                 << "x de R$" << (totalComJuros / parcelas) << endl;
            total = totalComJuros;
        }
    }

    // Registrar a compra no histórico
    if(totalCompras < MAX_COMPRAS) { //se for menor, haverá o registro
        time_t now = time(0);
        tm *ltm = localtime(&now);//apresentada a data da compra
        historicoCompras[totalCompras].data = to_string(ltm->tm_mday) + "/" + 
                                             to_string(1 + ltm->tm_mon) + "/" + 
                                             to_string(1900 + ltm->tm_year);
        historicoCompras[totalCompras].total = total;
        historicoCompras[totalCompras].formaPagamento = formaPagamento;
        historicoCompras[totalCompras].parcelas = parcelas;
        totalCompras++; //acrescenta
        
        salvarCompras();//guarda
    }

    salvarProdutos();//guarda

    cout << "Obrigado por comprar no Poffo Market!" << endl;
    totalCarrinho = 0;
    menuSaida();
}

//SAÍDA 
void menuSaida() {
    cout << "ATÉ A PRÓXIMA!💖" << endl;
    cout << "*Poffo Market agradece pela sua visita*" << endl;
    exit(0);
}

//CADASTRO/EXCLUSÃO
void menuCadastro() {
    int respostaMC;
    cout << endl;
    cout << "MENU" << endl;
    cout << "(1) Cadastrar Novo Produto" << endl;
    cout << "(2) Excluir Produto Existente" << endl;
    cout << "(3) Cadastrar Novo Setor " << endl;
    cout << "(4) Excluir Setor Existente" << endl;
    cout << "(5) Sair" << endl << endl;
    cin >> respostaMC;
    
    if(respostaMC == 1) {
       cadastrarProduto(); //vai pra esse
    } else if(respostaMC == 2) {
       excluirProduto(); //vai pra esse
    } else if(respostaMC == 3) {
       cadastrarSetor(); //vai pra esse
    } else if(respostaMC == 4) {
       excluirSetor(); //vai pra esse
    } else if(respostaMC == 5) {
       menuSaida(); //sair
    } else {
        cout << "VALOR INVÁLIDO, favor preenchê-lo novamente!";
        menuCadastro(); //volta
    }
}

void cadastrarProduto() {
    if(totalProdutos >= MAX_PRODUTOS) { //confere se já estourou a qtn de produtos
        cout << "ESPAÇO DE PRODUTOS CHEIO!" << endl;
        menuCadastro(); //se sim, volta
    }

    Produto novoProduto; //novo
    cout << "Nome do produto:";
    cin.ignore();
    getline(cin, novoProduto.nome);
    cout << "Setor do produto:";
    getline(cin, novoProduto.setor);
    cout << "Quantidade do produto:";
    cin >> novoProduto.quantidade;
    cout << "Valor por produto:";
    cin >> novoProduto.preço;
    novoProduto.vendidos = 0;

    //verificação se o produto já existe
    for(int i = 0; i < totalProdutos; i++) {
        if(produtos[i].nome == novoProduto.nome && produtos[i].setor == novoProduto.setor) {
            produtos[i].quantidade += novoProduto.quantidade;
            produtos[i].preço = novoProduto.preço; //atualiza o preço para o mais recente
            cout << "Produto já existente, atualização na área!" << endl;
            salvarProdutos();
            menuCadastro();
        }
    }

    produtos[totalProdutos] = novoProduto;
    totalProdutos++; //acrescenta

    cout << "Novo produto cadastrado!" << endl;
    salvarProdutos();
    menuCadastro();
}

void excluirProduto() {
    string nP;
    cout << "Nome do produto: ";
    cin.ignore();
    getline(cin, nP);

    for(int i = 0; i < totalProdutos; i++) {
        if(produtos[i].nome == nP) {
            for(int j = i; j < totalProdutos - 1; j++) {
                produtos[j] = produtos[j + 1];
            }
            totalProdutos--;
            cout << "SUCESSO!" << endl;
            salvarProdutos();
            menuCadastro();
            return;
        }
    }

    cout << "Produto não encontrado, favor informá-lo novamente!" << endl;
    excluirProduto();
}

void cadastrarSetor() {
    if(totalSetores >= MAX_SETORES) {
        cout << "ESPAÇO DE SETORES CHEIO!" << endl;
        menuCadastro();
        return;
    }

    Setor novoSetor;
    cout << "Nome do setor: ";
    cin.ignore();
    getline(cin, novoSetor.nome);

    setores[totalSetores] = novoSetor;
    totalSetores++;

    cout << "Novo setor cadastrado!" << endl;
    salvarSetores();
    menuCadastro();
}

void excluirSetor() {
    string nS;
    cout << "Nome do setor: ";
    cin.ignore();
    getline(cin, nS);

    for(int i = 0; i < totalSetores; i++) {
        if(setores[i].nome == nS) {
            for(int j = i; j < totalSetores - 1; j++) {
                setores[j] = setores[j + 1];
            }
            totalSetores--;
            cout << "SUCESSO!" << endl;
            salvarSetores();
            menuCadastro();
        }
    }

    cout << "Setor não encontrado, favor informá-lo novamente!" << endl;
    excluirSetor();
}

//ARQUIVOS.TXT
void salvarProdutos() {
    ofstream out("produtos.txt");
    for(int i = 0; i < totalProdutos; i++) {
        out << produtos[i].nome << endl;
        out << produtos[i].setor << endl;
        out << produtos[i].quantidade << endl;
        out << produtos[i].preço << endl;
        out << produtos[i].vendidos << endl;
    }
    out.close();
}

void lerProdutos() {
    ifstream in("produtos.txt");
    if(!in) {
        return; // Arquivo não existe ainda
    }

    while(getline(in, produtos[totalProdutos].nome)) {
        getline(in, produtos[totalProdutos].setor);
        in >> produtos[totalProdutos].quantidade;
        in >> produtos[totalProdutos].preço;
        in >> produtos[totalProdutos].vendidos;
        in.ignore(); // Para pular o \n após os números
        totalProdutos++;
    }
    in.close();
}

void salvarSetores() {
    ofstream out("setores.txt");
    for(int i = 0; i < totalSetores; i++) {
        out << setores[i].nome << endl;
    }
    out.close();
}

void lerSetores() {
    ifstream in("setores.txt");
    if(!in) {
        return; // Arquivo não existe ainda
    }
    while(getline(in, setores[totalSetores].nome)) {
        totalSetores++;
    }
    in.close();
}

void salvarCompras() {
    ofstream out("compras.txt");
    for(int i = 0; i < totalCompras; i++) {
        out<<historicoCompras[i].data << endl;
        out<<historicoCompras[i].total << endl;
        out<<historicoCompras[i].formaPagamento << endl;
        out<<historicoCompras[i].parcelas << endl;
    }
    out.close();
}

void lerCompras() {
    ifstream in("compras.txt");
    if(!in) {
        return; // Arquivo não existe ainda
    }

    while(getline(in, historicoCompras[totalCompras].data)) {
        in>>historicoCompras[totalCompras].total;
        in>>historicoCompras[totalCompras].formaPagamento;
        in>>historicoCompras[totalCompras].parcelas;
        in.ignore(); //Para pular o \n após os números
        totalCompras++;
    }
    in.close();
}

//MAIN

//CATALOGO INICIAL
// O programa abre com o mercado vazio se os arquivos .txt nao existirem,
// e um mercado vazio nao tem o que vender. Esta rotina popula os 10 setores
// com produtos de exemplo na primeira execucao, para o programa ser util
// desde o comeco. Depois disso, produtos.txt manda.
void carregarCatalogoInicial() {
    if(totalProdutos > 0) return; // ja existe catalogo, nao mexe

    struct ItemInicial { string nome; string setor; float qtd; float preco; };
    ItemInicial catalogo[] = {
        {"Banana Prata",        "Hortifruti", 40, 6.99},
        {"Maca Fuji",           "Hortifruti", 30, 9.49},
        {"Tomate Italiano",     "Hortifruti", 25, 7.29},
        {"Alface Crespa",       "Hortifruti", 20, 3.99},
        {"Picanha Bovina",      "Acougue",    15, 89.90},
        {"Peito de Frango",     "Acougue",    30, 18.90},
        {"Linguica Toscana",    "Acougue",    20, 24.90},
        {"Queijo Mussarela",    "Frios",      20, 42.90},
        {"Presunto Fatiado",    "Frios",      18, 34.90},
        {"Requeijao Cremoso",   "Frios",      25, 12.90},
        {"Arroz Tipo 1 5kg",    "Mercearia",  35, 27.90},
        {"Feijao Carioca 1kg",  "Mercearia",  40, 8.49},
        {"Oleo de Soja 900ml",  "Mercearia",  50, 7.29},
        {"Cafe Torrado 500g",   "Mercearia",  30, 18.90},
        {"Pao Frances",         "Padaria",    60, 0.90},
        {"Pao de Queijo 1kg",   "Padaria",    15, 22.90},
        {"Bolo de Cenoura",     "Padaria",    10, 16.90},
        {"Refrigerante 2L",     "Bebidas",    45, 8.99},
        {"Suco de Uva 1L",      "Bebidas",    30, 12.90},
        {"Agua Mineral 1.5L",   "Bebidas",    60, 3.49},
        {"Sabonete Glicerinado", "Higiene",   40, 3.99},
        {"Shampoo 350ml",       "Higiene",    25, 19.90},
        {"Papel Higienico 12",  "Higiene",    30, 24.90},
        {"Panela Antiaderente", "Utensilios", 10, 79.90},
        {"Jogo de Talheres 24", "Utensilios", 8,  49.90},
        {"Caderno Universitario", "Papelaria", 35, 12.90},
        {"Caneta Esferografica", "Papelaria", 80, 2.49},
        {"Racao para Gato 1kg", "PetShop",    20, 29.90},
        {"Osso para Cachorro",  "PetShop",    30, 9.90},
    };

    int n = sizeof(catalogo) / sizeof(catalogo[0]);
    for(int i = 0; i < n && totalProdutos < MAX_PRODUTOS; i++) {
        produtos[totalProdutos].nome       = catalogo[i].nome;
        produtos[totalProdutos].setor      = catalogo[i].setor;
        produtos[totalProdutos].quantidade = catalogo[i].qtd;
        produtos[totalProdutos].preço      = catalogo[i].preco;
        produtos[totalProdutos].vendidos   = 0;
        totalProdutos++;
    }
    salvarProdutos();
}

int main() {
    cout << "Olá! Simbora para o supermercado!!" << endl << endl;
   
    lerProdutos(); //exibir
    lerSetores(); //exibir
    lerCompras(); //exibir
    carregarCatalogoInicial(); //popula o mercado na primeira execucao
    
    loginUsuario(); //exibir
    
    salvarProdutos(); //guardar
    salvarSetores(); //guardar
    salvarCompras(); //guardar
    
    return 0;
}
