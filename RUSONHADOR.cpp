//Esse é o projeto de um grupo sonhador! Queremos um RU melhor!
//E aí, bora rupar?
#include <iostream>
#include <windows.h> //Usar o Sleep
#include <string>
#include <vector>
#include <cstdlib> //Para usar o system("cls")
#include <cmath> //Para usar funções matemáticas como floor
#include <sstream> //Para usar stringstream
#include <fstream> //Para usar manipulação de arquivos
#include <iomanip> //Para usar setprecision
#include <conio.h> //Para usar getch()
using namespace std;


// Funções auxiliares ---------------------------------------------------------------------------
void TextoMassa(string texto) //Função estética
{
	for (char c : texto)
	{
		cout << c;
		Sleep (10);
	}
}
void TextoEscolha(string texto, int vel) //Função estética mais lenta
{
	for (char c : texto)
	{
		cout << c;
		Sleep (vel);
	}
}
string Maiuscula(string texto)
{
	for (char &c : texto) { c = toupper(c); }
	return texto;
}




string FloatParaStringCom2Casas(float numero) // Converte float para string com 2 casas decimais
{
	float truncado = floor(numero * 100) / 100;  // trunca para 2 casas
    stringstream ss;
    ss << fixed << setprecision(2) << truncado; // força 2 casas decimais
    return ss.str();
}

string QuebraTexto()
{
    return "-------------------------------------------------------------------------------------------\n";
}


//------------------------------------------ Sessão Menus --------------------------------------------
void LimpaDeTela()
{
    system("cls");
    cout << "OBS:" << "Caso, você deseje sair do programa ou retornar ao menu, digite:\n" <<
    "'0' - Voltar ao menu\n" <<
    "'-1' - Sair do programa\n" << QuebraTexto();    
}

void MostrarOpcoesDeCadastro()
{
	TextoMassa("1- Cadastrar\n"
	"2- Entrar\n");
}

void MostrarOpcoesDoMenu()
{
	TextoMassa("1- Depositar dinheiro\n"
	"2- Transferir dinheiro\n"
	"3- Ver extrato\n"
	"4- Abrir QR code\n"
	"5- Ver cardápio\n"
	"6- Sair da conta\n");
}

void MostrarOpcoesDoMenu2()
{
	TextoMassa("1- Abrir QR code\n"
	"2- Ver cardápio\n"
	"3- Sair da conta\n");
}
void MostrarOpcoesDoMenuADM()
{
	TextoMassa("1- Alterar cardápio\n"
	"2- Ver cardápio\n"
	"3- Ver extrato de um usuário\n"
	"4- Simular um dia de R.U.\n"
	"5- Depositar dinheiro a um usuário\n"
	"6- Cadastrar novo usuário\n"
	"7- Ver usuários cadastrados\n"
	"8- Apagar usuário\n"
	"9- Sair da conta\n");
}

//------------- Funções auxiliares de verificação e escolha ----------------
int VerificarSaida(string b) // Função para verificar se o usuário quer sair ou voltar ao menu principal
{
    if (b == "0") { //Caso o usuário tenha inserido uma string
		TextoMassa("Voltando para a tela principal...\n");
		Sleep(500);
		LimpaDeTela();
		return -1;
}
    else if (b == "-1")
    {
        TextoMassa("Saindo do programa...\n" "Volte sempre! :)\n");
        Sleep(1000);
        exit(0);
    }
    return 1;
}

bool temAcento(const std::string& s) {
    for (unsigned char c : s) {
        if (c > 127) {        // caracteres fora do ASCII
            return true;      // inclui todos acentuados em UTF-8
        }
    }
    return false;
}

bool VerificarTamanhoCadastro(string cadastro, int tipo) //Verifica se o tamanho da matrícula ou do CPF está correto
{
	if (tipo == 1)
	{
		if(cadastro.size() == 9)
			return true;
		}
	else if (tipo == 2)
	{
		if(cadastro.size() == 11)
			return true;
	}
	return false;
}

bool EhDigito(string algo)
{
	
	for(char c : algo)
	{
		if (!isdigit(c)) return false;
		else if (c == ' ') return false;
	}
	return true;
}


string PrimeiroNome(string NomeCompleto)
{
	string PrimeiroNome = "";
	for (char c : NomeCompleto)
	{
		if (c == ' ')
			break;
		PrimeiroNome += c;
	}
	return PrimeiroNome;
}
 
bool TemEspaco(string a)
{
	for(char c : a)
	{
		if (c == ' ')
			return true;
	}
	return false;
}

bool VerificarGrana(string valor)
{
	for(char c : valor)
	{
		if (!isdigit(c) && c != '.' && c != ',')
			return false;
	}
	return true;
}

bool VerificarGranaPontoVirgula(string valor)
{
	for(char c : valor)
	{
		if( c == ',')
			return true;
	}
	return false;
}

bool ValidarCPF(const string& cpf)
{
    // 1. Não pode ser uma sequência repetida (ex: 11111111111)
    bool repetido = true;
    for (int i = 1; i < 11; i++)
    {
        if (cpf[i] != cpf[0])
        {
            repetido = false;
            break;
        }
    }
    if (repetido) return false;

    // 2. Calcular primeiro dígito verificador
    int soma = 0;
    for (int i = 0, peso = 10; i < 9; i++, peso--)
        soma += (cpf[i] - '0') * peso;

    int primeiroDV = (soma * 10) % 11;
    if (primeiroDV == 10) primeiroDV = 0;

    if (primeiroDV != (cpf[9] - '0'))
        return false;

    // 3. Calcular segundo dígito verificador
    soma = 0;
    for (int i = 0, peso = 11; i < 10; i++, peso--)
        soma += (cpf[i] - '0') * peso;

    int segundoDV = (soma * 10) % 11;
    if (segundoDV == 10) segundoDV = 0;

    if (segundoDV != (cpf[10] - '0'))
        return false;

    return true;
}

//------------------------------correção de bugs--------------------------------
int EscolherMenu(int MenorValor, int MaiorValor, bool PrimeiraVez)
{

	string escolha;
	int valor;
	TextoMassa("Escolha uma opção: ");
	while(true) {
		getline(cin, escolha);
		if(escolha.size() > 2)
		{
			TextoMassa("Opção não aceita. Tente Novamente: ");
			continue;
		}
		if (VerificarSaida(escolha) == -1)
		{
			return -1;
		}
		if (!EhDigito(escolha))
		{
			TextoMassa("É permitido inserir apenas número (positivo). Digite novamente: ");
			continue;
		}
		if(escolha.empty())
		{
			TextoMassa("Entrada vazia não é permitida. Tente novamente: ");
			continue;
		}
		valor = stoi(escolha);
		if(PrimeiraVez && valor == 69)
		{
			return 69;
		}
		if (valor < MenorValor || valor > MaiorValor)
		{
			TextoMassa("Opção não aceita. Tente Novamente: ");
			continue;
		}
		else return valor;
	}
}

bool SairDoMenu()
{	
	while (true) 
	{
		TextoMassa("Digite [ 0 ] para voltar ao menu principal ou [ -1 ] para sair do programa: ");
		string entrada;
		getline(cin, entrada);
		if (entrada == "0") {
			TextoMassa("Voltando ao menu principal...\n");
			Sleep(500);
			LimpaDeTela();
			break;
		} 
		else if (entrada == "-1") {
			TextoMassa("Saindo do programa...\n" "Volte sempre! :)\n");
			Sleep(1000);
			exit(0);
		}
		else 
		{
			TextoMassa("Opção inválida. Vamos tentar novamente.\n");
		}
			
	}
	return true;
}
string EscolherNome()
{
	string nome;
	bool valido;
	while(true)
	{
		valido = true;
		getline(cin, nome);
		if (nome.empty())
		{
			TextoMassa("Nome não pode ser vazio. Tente novamente: ");
			continue;
		}
		if(VerificarSaida(nome) == -1)
			return "-1";
		if (Maiuscula(nome) == "NIGGER")
		{
			TextoMassa("Por mais interessante que seja, esse nome não pode, ne? Tente novamente: ");	
			continue;
		
		}
		else if (Maiuscula(nome) == "NIGGA")
		{
			TextoMassa("Nigga é o seu pai");
			exit(0);
		}
		else if (temAcento(nome))
		{
			TextoMassa("O nome não pode ter acento");
			continue;
		}
		for (char c : nome)
		{
			if (isdigit(c))
			{
				TextoMassa("Nome não pode ter número. Tente novamente: ");
				valido = false;
				break;
			}
			if (c == ';' || c == '|' || c == '$' || c == '%' || c == '@' || c == '#' || c == '*' || c == '&')
			{
				TextoMassa("Nome não pode ter caracteres especiais. Tente novamente: ");
				valido = false;
				break;
			}
		}
		if (!valido)
			continue;
		else
			break;
	}
	string NewNome = ""; //Para retornar a primeira letra maiuscula e remover espaços extras
	bool inicio = true;
	bool Espaco = false;
	bool MeioFrase = false;
	bool PrimeiraPalavra = true;
	for (char c : nome)
	{
		if (!inicio)
		{
			if (c == ' ' && Espaco) 
				continue;
			else if (c == ' ' && !Espaco)
			{
				Espaco = true;
				MeioFrase = false;
				PrimeiraPalavra = false;
				NewNome += c;
			}
			else
			{		
				Espaco = false;
				if (PrimeiraPalavra)
					NewNome += tolower(c);
				else
					NewNome += c;
			}
		}
		else if (c == ' ')
			continue;
		else
		{
			inicio = false;
			NewNome += toupper(c);
			MeioFrase = true;
		}
	}
	return NewNome;
	
}

string TransferirUsuario(bool SAIR)
{
	string usuario;
	while(true)
	{
		getline(cin, usuario);
		if (usuario.empty())
		{
			TextoMassa("Usuário não pode ser vazio. Tente novamente: ");
			continue;
		}
		if (VerificarSaida(usuario) == -1)
			return "-1";
		if (usuario == "-2" && SAIR)	
			return "-2";
		if(!EhDigito(usuario))
		{
			TextoMassa("Apenas números são permitidos! Tente novamente: ");
			continue;
		}
		if (usuario.size() != 9 && usuario.size() != 11)
		{
			TextoMassa("Usuário deve ser uma matrícula (9 dígitos) ou um CPF (11 dígitos)! Tente novamente: ");
			continue;
		}
		if(usuario.size() == 11 && !ValidarCPF(usuario))
		{
			TextoMassa("CPF inválido! Tente novamente: ");
			continue;
		}
		return usuario;
	}
}
string EscolherUsuario(int tipo, string frase)
{
	bool valido;
	string usuario;
	while(true)
	{
		valido = true;
		if(tipo == 1)
		{
			TextoMassa(frase); //frase1
			getline(cin, usuario);
			if (usuario.empty())
			{
				TextoMassa("Matrícula não pode ser vazia. Tente novamente: ");
				continue;
			}
			if (VerificarSaida(usuario) == -1)
				return "-1";
			if (!VerificarTamanhoCadastro(usuario, 1))
			{
				TextoMassa("A matrícula deve ter 9 dígitos! Tente novamente!\n");
				continue;
			}

		}
		else if (tipo == 2)
		{
			TextoMassa("Digite seu CPF: "); //frase2
			getline(cin, usuario);
			if (usuario.empty())
			{
				TextoMassa("CPF não pode ser vazio. Tente novamente: ");
				continue;
			}
			if (VerificarSaida(usuario) == -1)
				return "-1";
			if (!VerificarTamanhoCadastro(usuario, 2))
			{
				TextoMassa("O CPF deve ter 11 dígitos! Tente novamente!\n");
				continue;
			}
		}
		for(char c : usuario)
		{
			if (c == ' ')
			{
				TextoMassa("Espaços não são permitidos! Tente novamente!\n");
				valido = false;
				break;
			}
			if (!isdigit(c))
			{
				TextoMassa("Apenas números são permitidos! Tente novamente!\n");
				valido = false;
				break;
			}
			if (tipo == 2 && !ValidarCPF(usuario))
			{
				TextoMassa("CPF inválido! Tente novamente!\n");
				valido = false;
				break;
			}
		}
		
		if (!valido)
			continue;
	return usuario;

	}
}

string DigitarSenhaAsterisco(string caracter)
{
	string senha;
	char ch;
	while (true) 
	{
		ch = getch();
        if (ch == 13) // Enter 
			break;
        else if (ch == 8) // Backspace
		{             
			if (!senha.empty()) 
			{
				senha.pop_back();
                cout << "\b \b";
            }
        } 
        else 
		{
            senha.push_back(ch);
            cout << caracter; // Exibe algo
        }
    }

    cout << endl;
	return senha;
}

string EscolherSenha(string caractere)
{
	string VerificarSenha;
	string senha;
	while(true)
	{
		while(true)
		{
			VerificarSenha = DigitarSenhaAsterisco(caractere);
			if(VerificarSenha.empty())
			{
				TextoMassa("Senha não pode ser vazia. Tente novamente: ");
				continue;
			}
			if (VerificarSaida(VerificarSenha) == -1)
				return "-1";
			if(VerificarSenha.size() < 4)
			{
				TextoMassa("A senha deve ter no mínimo 4 dígitos. Tente novamente: ");
				continue;
			}
			if(TemEspaco(VerificarSenha))
			{
				TextoMassa("A senha não pode ter espaços. Tente novamente: ");
				continue;
			}
			break;
			
		}
		TextoMassa("Confirme a senha: ");
		senha = DigitarSenhaAsterisco(caractere);
		if (VerificarSaida(senha) == -1)
			return "-1";
		if (senha != VerificarSenha)
		{
			TextoMassa("As senhas não coincidem.\n" "Digite a sua senha: ");
			continue;
		}
		else break;
	}

	return senha;

}
	
float EscolhaDeposito()
{
	bool Valido;
	bool Virgula;
	string Grana;
	while(true)
	{
		getline(cin, Grana);
		if(Grana.empty())
		{
			TextoMassa("O valor não pode estar vazio. Tente novamente: ");
			continue;
		}
		if(VerificarSaida(Grana) == -1)
		{
			return -1;
		}
		Valido = VerificarGrana(Grana);
		Virgula = VerificarGranaPontoVirgula(Grana);
		if (!Valido)
		{
			TextoMassa("O valor precisa ter números (positivos). Tente novamente: ");
			continue;
		}
		else if(Valido && Virgula)
		{
			TextoMassa("Use ponto ('.') em vez de vírgula (','). Tente novamente: ");
			continue;
		}
		else if(stof(Grana) > 10000)
		{
			TextoMassa("O valor máximo para depósito é R$ 10000. Tente novamente: ");
			continue;
		}
		return stof(Grana);
	}	
}

string EscolhaDia() {
	string dia;
	while (true) {
		getline(cin, dia);
		if (dia.empty()) {
			TextoMassa("Dia não pode ser vazio. Tente novamente: ");
			continue;
		}
		if (VerificarSaida(dia) == -1)
			return "-1";
		if (EhDigito(dia)) {
			TextoMassa("O dia não pode ser um número. Pode apenas ser letras\n" 
				"Tente novamente: ");
			continue;
		}
		dia = Maiuscula(dia);
		if (dia != "SEGUNDA" && dia != "TERCA" && dia != "QUARTA" && dia != "QUINTA" && dia != "SEXTA" && dia != "SABADO" && dia != "DOMINGO") {
			TextoMassa("Dia inválido. Use apenas os dias da semana (segunda a domingo, sem acentos). Tente novamente: ");
			continue;
		}
		return dia;
	}
}

// Classes principais --------------------------------------------------------------------
class Pessoa {
	private:
	string nome, matricula, CPF, senha;
	int TipoDePessoa; //1- Estudante da UnB, 2- Estudante de baixa renda da UnB, 3- Outros, 4- Administrador
	float Saldo;

	public:
	Pessoa(string a, string b, string c, string d, int f, float e)
	{
		nome = a;
		matricula = b;
		CPF = c;
		senha = d;
		TipoDePessoa = f;
		Saldo = e;
	}
	//Sessão de getters
	string get_nome() const { return nome; }
	string get_matricula() const { return matricula; }
	string get_CPF() const { return CPF; }
	string get_senha() const { return senha; }
	int get_TipoDePessoa() const { return TipoDePessoa; }
	float get_saldo() const { return Saldo;}
	
	//Sessão de setters
	void setSaldo(float transferencia)
	{
		Saldo = Saldo + transferencia;
	}
	void setSenha(string novaSenha)
	{
		senha = novaSenha;
	}
	string MostrarInformacoes() const
	{
		string informacoes = "Nome: " + nome + "\n" + "Tipo de Pessoa: " + to_string(TipoDePessoa) + "\n";
		if (TipoDePessoa == 1 || TipoDePessoa == 2)
			informacoes += "Matrícula: " + matricula + "\n";
		else
			informacoes += "CPF: " + CPF + "\n";
		informacoes += "Saldo: R$ " + FloatParaStringCom2Casas(Saldo) + "\n";
		return informacoes;
	}
};


// ---------------------- LISTA DO CARDÁPIO --------------------------
struct Refeicao {
    string padrao;
    string ovolacto;
    string vegetariano;
};

struct DiaCardapio {
    string dia;
    Refeicao cafe;
    Refeicao almoco;
    Refeicao jantar;
    DiaCardapio* prox;
};

class ListaCardapio {
private:
    DiaCardapio* inicio;

public:
    ListaCardapio() {
        inicio = nullptr;
    }

    void adicionarDia(string dia, Refeicao c, Refeicao a, Refeicao j) {
        DiaCardapio* novo = new DiaCardapio{dia, c, a, j, nullptr};
        if (inicio == nullptr) {
            inicio = novo;
            return;
        }
        DiaCardapio* aux = inicio;
        while (aux->prox != nullptr) aux = aux->prox;
        aux->prox = novo;
    }

    DiaCardapio* buscarDia(string dia) {
        DiaCardapio* aux = inicio;
        while (aux != nullptr) {
            if (Maiuscula(aux->dia) == Maiuscula(dia)) return aux;
            aux = aux->prox;
        }
        return nullptr;
    }

    void mostrarCardapio(DiaCardapio* d) {
        if (d == nullptr) {
            TextoMassa("Dia não encontrado!\n");
            return;
        }

        cout << "\n------------ CARDÁPIO DE " << Maiuscula(d->dia) << " ------------\n\n";
        cout << "CAFÉ DA MANHÃ:\n";
        cout << "  Padrão: " << d->cafe.padrao << "\n";
        cout << "  Ovolacto: " << d->cafe.ovolacto << "\n";
        cout << "  Vegetariano: " << d->cafe.vegetariano << "\n\n";

        cout << "ALMOÇO:\n";
        cout << "  Padrão: " << d->almoco.padrao << "\n";
        cout << "  Ovolacto: " << d->almoco.ovolacto << "\n";
        cout << "  Vegetariano: " << d->almoco.vegetariano << "\n\n";

        cout << "JANTAR:\n";
        cout << "  Padrão: " << d->jantar.padrao << "\n";
        cout << "  Ovolacto: " << d->jantar.ovolacto << "\n";
        cout << "  Vegetariano: " << d->jantar.vegetariano << "\n\n";
    }

    void alterarDia(string dia) {
        DiaCardapio* d = buscarDia(dia);
        if (!d) {
            TextoMassa("Dia não encontrado!\n");
            return;
        }

        int opc;
        while (true) {
            TextoMassa("O que deseja alterar?\n"
                       "1 - Café da Manhã\n"
                       "2 - Almoço\n"
                       "3 - Jantar\n"
                       "4 - Voltar\n");
            opc = EscolherMenu(1, 4, false);
            if (opc == -1 || opc == 4) break;

            Refeicao* r;
            if (opc == 1) r = &d->cafe;
            else if (opc == 2) r = &d->almoco;
            else r = &d->jantar;

            TextoMassa("Digite o novo prato Padrão: ");
            getline(cin, r->padrao);

            TextoMassa("Digite o novo prato Ovolacto: ");
            getline(cin, r->ovolacto);

            TextoMassa("Digite o novo prato Vegetariano: ");
            getline(cin, r->vegetariano);

            TextoMassa("Alteracao realizada!\n");
			salvarEmArquivo();
			Sleep(1000);
			TextoMassa("Voltando para o menu...\n");
			Sleep(1000);
			LimpaDeTela();
			return;
		
		}
    }
	
	void salvarEmArquivo() {
    ofstream arq("Cardapio.txt", ios::trunc);
    if (!arq.is_open()) {
        cout << "Erro ao salvar o cardápio!\n";
        return;
    }

    DiaCardapio* aux = inicio;
    while (aux != nullptr) {
        arq << "DIA:" << aux->dia << "\n";
        arq << "CAFE:" << aux->cafe.padrao << "|" 
                        << aux->cafe.ovolacto << "|" 
                        << aux->cafe.vegetariano << "\n";

        arq << "ALMOCO:" << aux->almoco.padrao << "|" 
                          << aux->almoco.ovolacto << "|" 
                          << aux->almoco.vegetariano << "\n";

        arq << "JANTAR:" << aux->jantar.padrao << "|" 
                          << aux->jantar.ovolacto << "|" 
                          << aux->jantar.vegetariano << "\n";

        arq << "\n";
        aux = aux->prox;
    }

    arq.close();
}
void carregarDoArquivo() {
    ifstream arq("Cardapio.txt");
    if (!arq.is_open()) {
        return;
    }

    string linha, dia;
    while (getline(arq, linha)) {
        if (linha.substr(0, 4) == "DIA:") {
            dia = linha.substr(4);

            Refeicao c, a, j;

            getline(arq, linha); // CAFE
            {
                string dados = linha.substr(5);
                stringstream ss(dados);
                getline(ss, c.padrao, '|');
                getline(ss, c.ovolacto, '|');
                getline(ss, c.vegetariano);
            }

            getline(arq, linha); // ALMOCO
            {
                string dados = linha.substr(7);
                stringstream ss(dados);
                getline(ss, a.padrao, '|');
                getline(ss, a.ovolacto, '|');
                getline(ss, a.vegetariano);
            }

            getline(arq, linha); // JANTAR
            {
                string dados = linha.substr(7);
                stringstream ss(dados);
                getline(ss, j.padrao, '|');
                getline(ss, j.ovolacto, '|');
                getline(ss, j.vegetariano);
            }

            adicionarDia(dia, c, a, j);
        }
    }

    arq.close();
}

};

void ImprimirQRCODE() {
    const int N = 9;
    bool qr[N][N] = {0};

    auto finder = [&](int r, int c) {
        qr[r][c] = qr[r][c+1] = qr[r][c+2] =
        qr[r+1][c] = qr[r+1][c+2] =
        qr[r+2][c] = qr[r+2][c+1] = qr[r+2][c+2] = true;
    };

    finder(0,0);
    finder(0,N-3);
    finder(N-3,0);

    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            if(!qr[i][j])
                qr[i][j] = ((i+j) % 2 == 0);
        }
    }

    cout << "\n";
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            cout << (qr[i][j] ? "██" : "  ");
        }
        cout << "\n";
    }
    cout << "\n";
}


class Sistema //Classe que usa a classe Pessoa
{
	private:
	vector <Pessoa> Pessoas; //Todas as pessoas cadastradas no sistema
	ListaCardapio cardapio;

	public:
	    ListaCardapio& getCardapio() {
        return cardapio;
    }

	Pessoa get_Pessoas(int i) { return Pessoas [i];}
	void setSaldoPessoa(int i, float valor) { Pessoas[i].setSaldo(valor); }
	void CadastroPadrao() //Cadastro de pessoas padrão para testes
	{
		Pessoa p1("Boina", "251018890", "0", "boina", 1, 0);
		Pessoa p2("Luqueta", "251011844", "0", "luqueta", 2, 0);
		Pessoa p3("Davi", "251040013", "0", "davi", 1, 0);
		Pessoa p4("Dramatico", "251019655", "0", "diego", 1, 0);
		Pessoa p5("Vinícius", "0", "80887791115", "vinicius", 3, 0);
		Pessoa p6("Sonhador", "0", "00000000000", "sonhador", 4, 0);
		Pessoas.push_back(p1);
		Pessoas.push_back(p2);
		Pessoas.push_back(p3);
		Pessoas.push_back(p4);
		Pessoas.push_back(p6);
	}
	

	void MostrarTodasAsPessoas()
	{
		int contador = 0;
		cout << QuebraTexto();
		for (const auto& pessoa : Pessoas)
		{
			cout << "Indice: " << contador << endl;
			TextoEscolha(pessoa.MostrarInformacoes() + QuebraTexto(), 0);
			contador++;
		}
	}

	int tamanhoPessoas() { return Pessoas.size(); }
	int  ValidarCadastro(int tipo, string informacao, int NumeroPessoaDeCadastro) //Verifica se a matrícula ou o CPF já estão cadastrados ou se a senha está correta
	{
		for (int i = 0; i < Pessoas.size(); i++)
		{
			if (tipo == 1) //Verifica matrícula ou CPF
			{
				if (informacao.size() == 9)
				{
					if (Pessoas[i].get_matricula() == informacao)
					{
						return i; //Matrícula encontrada
					}
				}
				else if (Pessoas[i].get_CPF() == informacao)
				{
					return i; //CPF encontrado
				}
			}
			else if (tipo == 2) //Verifica senha
			{
				if (Pessoas[NumeroPessoaDeCadastro].get_senha() == informacao)
				{
					return 1; //Senha correta
				}
			}
		}
		return -2; //Não encontrado
	}

	void GravarDados(vector<Pessoa>& pessoas){
		ofstream arquivo("Data.txt", ios::trunc);
		if(!arquivo){
			cout << "Erro ao abrir o arquivo!" << endl;
			return;
		}

		for(const auto& p : pessoas) {
			arquivo << p.get_CPF() << ';';
			arquivo << p.get_matricula() << ';';
			arquivo << p.get_nome() << ';';
			arquivo << fixed << setprecision(2) << p.get_saldo() << ';';
			arquivo << p.get_senha() << ';';
			arquivo << p.get_TipoDePessoa() << '\n';
		}
		arquivo.close();
	}

	void ApagarPessoa(int indice)
	{
		Pessoas.erase(Pessoas.begin() + indice);
		GravarDados(Pessoas);
	}

	void CriarArquivo(const string& nomeArquivo, vector<Pessoa>& pessoas)
	{
		ifstream teste(nomeArquivo);
		if (!teste.is_open()) {
			ofstream novo(nomeArquivo);
			novo.close();

			// só grava se houver algo no vetor
			if (!pessoas.empty()) {
				GravarDados(pessoas);
				TextoMassa("Esse é o projeto de um grupo sonhador!\n");
				Sleep(500);
				TextoMassa("Estamos aqui, porque queremos um R.U. melhor!\n");
				Sleep(1000);
				system("cls");
				TextoEscolha("E aí...", 30);
				Sleep(1000); 
				system("cls");
				TextoEscolha("----- Bora rupar? -----\n", 30);
				Sleep(2000);
				system("cls");
			}

		}
		teste.close();
	}
		vector<Pessoa>& get_TodasAsPessoas(){ return Pessoas; }

	void CarregarDados(vector<Pessoa>& pessoas){
		
		CriarArquivo("Data.txt", pessoas);
		ifstream arquivo("Data.txt");
		if(!arquivo){
			cout << "Erro ao abrir o arquivo!" << endl;
			exit(0);
		}
		pessoas.clear(); //para evitar duplicar o cadastro
		string linha;
		while(getline(arquivo,linha)){
			if(linha.empty()) continue;

			stringstream ss(linha);
			string CPF, matricula, nome, saldoStr, senha, tipoStr;

			if (!getline(ss, CPF, ';'))         continue;
			if (!getline(ss, matricula, ';'))   continue;
			if (!getline(ss, nome, ';'))        continue;
			if (!getline(ss, saldoStr, ';'))    continue;
			if (!getline(ss, senha, ';'))       continue;
			if (!getline(ss, tipoStr, ';'))     continue;

			float saldo = 0.0f;
			try {saldo = stof(saldoStr); } catch (...) { saldo = 0.0f; }

			int tipo = 1;
			try { tipo = stoi(tipoStr); } catch (...) { tipo = 1; }


			Pessoa p(nome, matricula, CPF, senha, tipo, saldo);
			pessoas.push_back(p);
		}

		arquivo.close();
	}
	
	void MudarSenha(string Usuario, string caractere)
	{
		string novaSenha;
		int indice = ValidarCadastro(1, Usuario, 0);
		TextoMassa("Digite a nova senha: ");
		novaSenha = EscolherSenha(caractere);
		if (VerificarSaida(novaSenha) == -1)
			return;
		Pessoas[indice].setSenha(novaSenha);
		GravarDados(Pessoas);
		TextoMassa("Senha alterada com sucesso!\n");
	}

	void Cadastrar(string frase1, string frase2, string frase3, string frase4, string frase5, string caractere)
	{
		string nome, matricula, CPF, senha;
		int TipoDePessoa;
		TextoMassa(frase1);
		TipoDePessoa = EscolherMenu(1, 3, false);
		if (TipoDePessoa == -1) 
			return;
		TextoMassa (frase2); //Frase2
		if ((nome = EscolherNome()) == "-1")
			return;
		while(true)
		{
			if (TipoDePessoa == 1 || TipoDePessoa == 2) //Se for estudante da UnB, pede matrícula
			{
				CPF = "0";
				matricula = EscolherUsuario(1, frase4);
				if (matricula == "-1")
					return;
				//Validações de matrícula
				if (ValidarCadastro(1, matricula, 0) != -2) {
					TextoMassa("Usuário já cadastrado. Tente novamente!\n");
				}
				else break;
			}

			else
				{
				matricula = "0";
				if ((CPF = EscolherUsuario(2, frase5)) == "-1")
					return;
				//Validações de CPF
				if (ValidarCadastro(1, CPF, 0) != -2) {
					TextoMassa("Usuário já cadastrado. Tente novamente!\n");
				}
				else break;
			}
		}
		TextoMassa(frase3); //Frase3
		senha = EscolherSenha(caractere);
		if (senha== "-1")
			return;

		Pessoa p(nome, matricula, CPF, senha, TipoDePessoa, 0);
		Pessoas.push_back(p);
		GravarDados(Pessoas);
		TextoMassa("Cadastro realizado com sucesso!\n" "Voltando ao menu principal...\n");
		Sleep(1000);
		LimpaDeTela();
	}

	// aqui é a funçao que registra a movimentaçao
	void RegistrarExtrato (string usuario, string descricao, float valor) {
		if(usuario.empty() || usuario == "0") {
			cout << "Usuário inválido para registrar extrato!\n";
			return;
			}
		string nomeArquivo =  "extrato_" + usuario + ".txt";
		ofstream arquivo(nomeArquivo, ios::app);
		if (!arquivo.is_open()) {
			cout << "Erro ao abrir o arquivo de extrato!" << nomeArquivo << endl;
			return;
		}
			arquivo << descricao << "| Valor: R$" << fixed << setprecision(2) << valor << "\n";	
			arquivo.close();
		}
		// aqui é a funçao que lê o extrato
	void VerExtrato(string usuario) {
		string nomeArquivo = "extrato_" + usuario + ".txt";
		ifstream arquivo(nomeArquivo);
		if (!arquivo.is_open()) {
			TextoMassa("Opaa\nSem movimentações ainda.\n");
			return;
		}
		string linha;
		TextoEscolha("------------------- Extrato ------------------\n", 5);
		while (getline(arquivo, linha)) {
			TextoEscolha(linha + "\n", 5);
		}
		arquivo.close();
		TextoEscolha("\nDinheiro total: R$ " + FloatParaStringCom2Casas(Pessoas[ValidarCadastro(1, usuario, 0)].get_saldo()) + "\n", 5);

		TextoEscolha("---------------------------------------------\n", 5);
	}

	int Entrar(string caractere)
	{
		string usuario, senha;
		int UsuarioCadastrado = -1; //Índice da pessoa que está tentando logar
		//Loop para pedir usuário e senha até que o login seja bem-sucedido ou o usuário decida sair

		while(true)
		{
			TextoMassa("Digite seu usuário (matrícula ou CPF): ");
			getline(cin, usuario);
			if(usuario.empty())
			{
				TextoMassa("Usuário não pode ser vazio. Tente novamente!\n");
				continue;
			}
			if (VerificarSaida(usuario) == -1)
				return -1;
			if ((usuario.size() != 9 && usuario.size() != 11) || !EhDigito(usuario)) //Verifica se o tamanho do usuário está correto
			{
				TextoMassa("Usuário inválido. Tente novamente!\n");
				continue;
			}
			UsuarioCadastrado = ValidarCadastro(1, usuario, 0); //Verifica se o usuário está cadastrado
			if(UsuarioCadastrado == -2) //Se não estiver cadastrado, pede o usuário novamente
				{
				UsuarioCadastrado = -1; //Reseta o índice
				TextoMassa("Matrícula incorreta. Tente novamente!\n");
				continue;
			}
			while(true)
			{
				TextoEscolha("-------------------------------------------------\n", 5);
				TextoEscolha("--- (Caso tenha esquecido a senha, digite -2) ---\n"
						   "-------------------------------------------------\n" 
					"Digite a senha: ", 5);
				senha = DigitarSenhaAsterisco(caractere);
				if (senha.empty())
				{
					TextoMassa("Senha não pode ser vazia. Tente novamente!\n");
					continue;
				}
				if (VerificarSaida(senha) == -1)
					return -1;
				if (senha == "-2")
				{
					MudarSenha(usuario, caractere);
					TextoMassa("Voltando para a tela principal...\n");
					Sleep(500);
					LimpaDeTela();
					return -1;
				}		
				break;		
			}

			if (ValidarCadastro(2, senha, UsuarioCadastrado) == -2) //Verifica se a senha está correta
			{
				TextoMassa("Senha incorreta. Digite o usuário novamente.\n");
				continue;
			}
			TextoMassa("\nLogin realizado com sucesso!\n");
			TextoMassa ("Carregando sistema...\n");
			Sleep(1000);
			LimpaDeTela();
			return UsuarioCadastrado; //Retorna o índice da pessoa que fez login
		}
	}

	bool VerificarPossibilidadeDeDeposito(int usuario, string frase)
	{
		if (Pessoas[usuario].get_TipoDePessoa() == 2)
		{
			TextoMassa(frase);
			return false;
		}
		return true;
	}
	bool DepositarDinheiro(int usuario, string frase) //Aumenta o valor do saldo da pessoa
	{
		float valor;
		TextoMassa("Digite o valor que deseja depositar: ");
		valor = EscolhaDeposito();
		if (valor == -1)
			return false;
		if (!VerificarPossibilidadeDeDeposito(usuario, frase))
		{
			TextoMassa("Usuários de baixa renda não podem depositar dinheiro.\n");
			return false;
		}

		setSaldoPessoa(usuario, valor);
		// Registrar extrato para quem depositou
		string id = Pessoas[usuario].get_CPF() != "0"
		?  Pessoas[usuario].get_CPF()
		: Pessoas[usuario].get_matricula();
		RegistrarExtrato(id, "\n" + frase, valor);
			return true;
	}


	int Transferir(int NumeroCadastro) //Transfere dinheiro de uma pessoa para outra
	{
		string UsuarioTransferencia;
		float Valor;
		int idxDestinatario;
		string idRemetente = Pessoas[NumeroCadastro].get_CPF() != "0" ?
		Pessoas[NumeroCadastro].get_CPF() :
		Pessoas[NumeroCadastro].get_matricula();
		while(true)
		{	
			TextoMassa("A qual usuário você deseja transferir?\n" "Digite o CPF ou a matrícula do usuário: ");
			UsuarioTransferencia = TransferirUsuario(false);
			if (UsuarioTransferencia == "-1")
				return -1;
			idxDestinatario = ValidarCadastro(1, UsuarioTransferencia, 0);
			if (idxDestinatario == -2) //Verifica se o usuário que vai receber a transferência está cadastrado
			{
				TextoMassa("Usuário não encontrado. Tente novamente!\n");
				TextoMassa(QuebraTexto());
				continue;
			}
			else if (idxDestinatario == NumeroCadastro) //Verifica se o usuário não está tentando transferir para ele mesmo
			{
				TextoMassa("Você não pode transferir para você mesmo. Tente novamente!\n");
				TextoMassa(QuebraTexto());
				continue;
			}
			break;
		}
		while(true)
		{
			TextoMassa("Digite o valor que deseja transferir: ");
			Valor = EscolhaDeposito();
			if (Valor == -1)
				return -1;
			if (Valor > get_Pessoas(NumeroCadastro).get_saldo()) //Verifica se o usuário tem saldo suficiente
			{
				TextoMassa("Saldo insuficiente. Tente novamente.\n");
				continue;
			}
			setSaldoPessoa(NumeroCadastro, -Valor); //Retira o valor do saldo da pessoa que está transferindo
			setSaldoPessoa(idxDestinatario, Valor); //Adiciona o valor ao saldo da pessoa que está recebendo


			string idRemetenteT = Pessoas[NumeroCadastro].get_nome() + " (" + idRemetente + ")";

			string idDestinatario = Pessoas[idxDestinatario].get_CPF() != "0" ?
			Pessoas[idxDestinatario].get_CPF() :
			Pessoas[idxDestinatario].get_matricula();
			string idDestinatarioT = Pessoas[idxDestinatario].get_nome() + " (" + idDestinatario + ")";
			RegistrarExtrato(idRemetente, "\nRUpagem para " + idDestinatarioT, -Valor);
			RegistrarExtrato(idDestinatario, "\nRUpagem recebida de " + idRemetenteT, Valor);
			
			TextoMassa("Transferência realizada com sucesso!\n" "Voltando ao menu principal...\n");
			Sleep(2000);
			LimpaDeTela();
			return 1;

		}

	}
	void RefeicaoPadrao() 
	{
		Refeicao cafePadrao = {"Pão com manteiga", "Pão com ovo", "Pão com pasta de soja"};
		Refeicao almocoPadrao = {"Arroz, feijão, frango", "Arroz, feijão, omelete", "Arroz, feijão, legumes"};
		Refeicao jantarPadrao = {"Sopa de carne", "Sopa com ovo", "Sopa vegetariana"};

		getCardapio().adicionarDia("Segunda", cafePadrao, almocoPadrao, jantarPadrao);
		getCardapio().adicionarDia("Terca", cafePadrao, almocoPadrao, jantarPadrao);
		getCardapio().adicionarDia("Quarta", cafePadrao, almocoPadrao, jantarPadrao);
		getCardapio().adicionarDia("Quinta", cafePadrao, almocoPadrao, jantarPadrao);
		getCardapio().adicionarDia("Sexta", cafePadrao, almocoPadrao, jantarPadrao);
		getCardapio().adicionarDia("Sabado", cafePadrao, almocoPadrao, jantarPadrao);
		getCardapio().adicionarDia("Domingo", cafePadrao, almocoPadrao, jantarPadrao);
	
		getCardapio().salvarEmArquivo();
	}

	string AdicionarPagantes(int TipoRefeicao)
	{
		string id;
		string Usuario;
		string Extrato = "";
		string TipoRefeicaoString;
		 switch(TipoRefeicao)
		{
			case 1: 
				TipoRefeicaoString = "Café da manhã";
			break;

			case 2: 
				TipoRefeicaoString = "Almoço";
			break;
			case 3: 
				TipoRefeicaoString = "Jantar";
		}
		int NumeroUsuario = 1;
		int indiceUsuario[Pessoas.size()];
		indiceUsuario[0] = -5;
		float ValorRefeicaoNormal, ValorRefeicaoEspecial;
		switch(TipoRefeicao)
		{
			case 1: 
				ValorRefeicaoNormal = 7.05;
				ValorRefeicaoEspecial = 2.85;
			break;

			case 2: 
				ValorRefeicaoNormal = 15.20;
				ValorRefeicaoEspecial = 6.10;
			break;
			case 3: 
				ValorRefeicaoNormal = 15.20;
				ValorRefeicaoEspecial = 6.10;
		}
		TextoMassa("Digite os usuários que irão fazer a refeição.\n"
			"Quando terminar, digite [ -2 ] para finalizar a escolha dos usuários para a simulação.\n");
		while(true)
		{
			if (NumeroUsuario > Pessoas.size())
			{
				TextoMassa("Número máximo de usuários atingido.\n");
				break;
			}

			TextoMassa("Digite a matrícula ou o CPF do usuário " + to_string(NumeroUsuario) + ": ");
			Usuario = TransferirUsuario(true);
			if (Usuario == "-2")
			{
				if(indiceUsuario[0] == -5)
				{
					TextoMassa("Nenhum usuário foi adicionado. Vamos voltar ao menu então.\n");
					TextoMassa("Voltando ao menu principal...\n");
					Sleep(1000);
					LimpaDeTela();
					return "-1";
				}
				else
					break;
			}	
			if (Usuario == "-1")
				return "-1";
			indiceUsuario[NumeroUsuario - 1] = ValidarCadastro(1, Usuario, 0);
			if ((Pessoas[indiceUsuario[NumeroUsuario - 1]].get_saldo() < ValorRefeicaoNormal) && 
				(Pessoas[indiceUsuario[NumeroUsuario - 1]].get_TipoDePessoa() != 2))
			{
				TextoMassa("Usuário não possui saldo suficiente para fazer a refeição. Tente novamente.\n");
				indiceUsuario[NumeroUsuario - 1] = -5;
				continue;
			}
			NumeroUsuario++;
		}
		for (int i = 0; i < NumeroUsuario - 1; i++)
		{
			if (Pessoas[indiceUsuario[i]].get_TipoDePessoa() == 2) //Estudante de baixa renda
			{
				Extrato = Extrato + "O usuário " + Pessoas[indiceUsuario[i]].get_nome() + " (" + Pessoas[indiceUsuario[i]].get_matricula() + ")" 
				" de baixa renda fez uma refeição no R.U.\n";
			}
			else if (Pessoas[indiceUsuario[i]].get_TipoDePessoa() == 1) //Estudante
			{
				setSaldoPessoa(indiceUsuario[i], -ValorRefeicaoEspecial);
				id = Pessoas[indiceUsuario[i]].get_matricula();
				RegistrarExtrato(id, "\nRefeição feita de " + TipoRefeicaoString, -ValorRefeicaoEspecial);
				Extrato = Extrato + "O usuário " + Pessoas[indiceUsuario[i]].get_nome() + " (" + Pessoas[indiceUsuario[i]].get_matricula() + ")" 
				" fez uma refeição no R.U. no valor de: " + FloatParaStringCom2Casas(ValorRefeicaoEspecial) + "\n";
			}
			else //Outros
			{
				setSaldoPessoa(indiceUsuario[i], -ValorRefeicaoNormal);
				id = Pessoas[indiceUsuario[i]].get_CPF();
				RegistrarExtrato(id, "\nRefeição feita de " + TipoRefeicaoString + " ", -ValorRefeicaoNormal);
				
				Extrato = Extrato + "O usuário " + Pessoas[indiceUsuario[i]].get_nome() + " (" + Pessoas[indiceUsuario[i]].get_CPF() + ")" 
				" fez uma refeição no R.U. no valor de: " + FloatParaStringCom2Casas(ValorRefeicaoNormal) + "\n";
			}
		}
		
		return Extrato;
	}

	void SimularDiaRU()
	{
		string dia;
		int turno;
		TextoMassa("Vamos simular um dia no R.U.!\n" 
			"Escolha um dia da semana em que terá refeição no R.U. (segunda a domingo): ");
		dia = EscolhaDia();
		if (dia == "-1")
			return;
		TextoMassa("Agora vamos escolher qual turno você quer simular:\n"
			"1 - Café da manhã\n"
			"2 - Almoço\n"
			"3 - Jantar\n");
		turno = EscolherMenu(1, 3, false);
		if (turno == -1)
			return;
		TextoMassa("Agora, digite quais usuários irão fazer a refeição!\n");
		string resultado = AdicionarPagantes(turno);
		if (resultado == "-1") 
		{
			return;
		}
		else 
		{
			TextoMassa("Simulação realizada com sucesso! Veja o resumo abaixo!\n");
			TextoEscolha(QuebraTexto() + "Refeição do dia " + dia + ":\n" + resultado + QuebraTexto(), 0);
			if(SairDoMenu())
				return;
		}
	}
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
	system("cls");
	    
		Sistema RUPay;
		string NomeCadastrado;
		string fofis = "*"; //caractere para esconder a senha
		int escolha, TipoPessoa;
		int NumeroUsuarioLogado = -1;
		RUPay.CadastroPadrao();
		RUPay.CarregarDados(RUPay.get_TodasAsPessoas());

		// ----------- CARDÁPIO PADRÃO -----------------------
// Primeiro tentamos carregar o cardápio do arquivo
RUPay.getCardapio().carregarDoArquivo();

// Se o arquivo não existia, criamos o padrão
if (RUPay.getCardapio().buscarDia("Segunda") == nullptr) 
	RUPay.RefeicaoPadrao();

TextoMassa("OBS: Caso, você deseje sair do programa ou retornar ao menu, digite:\n"
		"'0' - Voltar ao menu\n"
		"'-1' - Sair do programa\n" + QuebraTexto());
	while(true)
	{  
        while(true)
        {
            if (NumeroUsuarioLogado + 1 > 0)
                break;
            TextoMassa("Seja-bem vindo ao R.U. Pay!\n"
            "O que deseja? \n");
            MostrarOpcoesDeCadastro();
			escolha = EscolherMenu(1, 2, true);
            if (escolha == -1)
                continue;
			if (escolha == 69)
			{
				if(fofis == "♥")
				{	
					TextoMassa("Modo fofis desativado! Você é chato :(\n");
					fofis = "*";
					Sleep(1500);
					LimpaDeTela();
				}
				
				else if (fofis == "*")
				{
					TextoMassa("Modo fofis ativado ♥ ♥ ♥ !\nTente colocar alguma senha\n");
					for (int i = 0; i < 3; i++)
					{
						TextoMassa("( ͡° ͜ʖ ͡°)   ");
					}
					fofis = "♥";
					Sleep(2500);
					LimpaDeTela();
				}
					continue;
			}
            switch(escolha) //Menu de cadastro ou login
            {
                case 1:
                    RUPay.Cadastrar("Diga se você é um:\n"
		"1- Estudante da UnB\n"
		"2- Estudante de baixa renda da UnB\n"
		"3- Outros\n", 
		"Agora, digite o seu nome: ", 
		"Agora digite a sua senha: ", 
		"Digite sua matrícula (9 dígitos): ",
		"Digite seu CPF (11 dígitos): ", 
		fofis);
					continue;
					break;
                case 2:
                    NumeroUsuarioLogado = RUPay.Entrar(fofis);
					if (NumeroUsuarioLogado == -1)
					continue;
					break;
                default:
                    TextoMassa("Opção inválida. Por favor, tente novamente.\n");
            }

        }
    Pessoa UsuarioAtual = RUPay.get_Pessoas(NumeroUsuarioLogado); //Índice para mostrar informações do usuário
    
	NomeCadastrado = PrimeiroNome(UsuarioAtual.get_nome());
	TipoPessoa = UsuarioAtual.get_TipoDePessoa();

	// Menu especial para ADMINISTRADOR (Tipo 4)
	while(TipoPessoa == 4)
	{	
		TextoMassa("Bem-vindo ao R.U. Pay, chefe "  + NomeCadastrado + "!\n" "Como podemos ajudar hoje?\n");     //Menu do administrador
		MostrarOpcoesDoMenuADM();
		escolha = EscolherMenu(1, 9, false);
		if (escolha == -1)
			continue;
		switch (escolha) {
			case 1 : // Gerenciar Cardápio
				TextoMassa(QuebraTexto());
				{
					TextoMassa("Digite o dia da semana (Segunda a Domingo): ");
					string dia = EscolhaDia();
					if (dia == "-1")
						break;
					RUPay.getCardapio().alterarDia(dia);
					continue;
				}
				break;

			case 2 : // Ver cardapio
			{
				TextoMassa("Digite o dia da semana (Segunda a Domingo): ");
				string dia = EscolhaDia();
				string r;
				if (dia == "-1")
					break;
				DiaCardapio* d = RUPay.getCardapio().buscarDia(dia);
				RUPay.getCardapio().mostrarCardapio(d);
				if(SairDoMenu())
					break;
			}
			case 3 : // Ver extrato de um usuário
			{
				string usuarioExtrato;
				int idxUsuarioExtrato;
				bool Sair = false;
				while(true)
				{
					TextoMassa("Escolha de qual usuário você deseja ver o extrato: ");
					usuarioExtrato = TransferirUsuario(false);
					if (usuarioExtrato == "-1") {
						Sair = true;
						break;
					}
					idxUsuarioExtrato = RUPay.ValidarCadastro(1, usuarioExtrato, 0);
					if (idxUsuarioExtrato == -2) //Verifica se o usuário que vai receber a transferência está cadastrado
					{
						TextoMassa("Usuário não encontrado. Tente novamente!\n");
						TextoMassa(QuebraTexto());
						continue;
					}
					break;
				}
				if (Sair)
					break;
				string id = RUPay.get_Pessoas(idxUsuarioExtrato).get_CPF() != "0" ?
							RUPay.get_Pessoas(idxUsuarioExtrato).get_CPF() :
							RUPay.get_Pessoas(idxUsuarioExtrato).get_matricula();
				RUPay.VerExtrato(id);
				if(SairDoMenu())
					break;
			}
			break;
			case 4 : // Simular um dia de R.U.
				RUPay.SimularDiaRU();
					break;
			case 5 : // Depositar dinheiro a um usuário
			{
				string usuarioDeposito;
				int idxUsuarioDeposito;
				bool Sair = false;
				while(true)
				{
					TextoMassa("Escolha o usuário ao qual você deseja depositar: ");
					usuarioDeposito = TransferirUsuario(false);
					if (usuarioDeposito == "-1") {
						Sair = true;
						break;
					}
					idxUsuarioDeposito = RUPay.ValidarCadastro(1, usuarioDeposito, 0);
					if (idxUsuarioDeposito == -2) //Verifica se o usuário que vai receber a transferência está cadastrado
					{
						TextoMassa("Usuário não encontrado. Tente novamente!\n");
						TextoMassa(QuebraTexto());
						continue;
					}
					break;
				}
				if (Sair)
					break;
				if(RUPay.DepositarDinheiro(idxUsuarioDeposito, "Depósito realizado pelo administrador no valor de:"));
				TextoMassa("Depósito realizado com sucesso!\n" "O usuário " + RUPay.get_Pessoas(idxUsuarioDeposito).get_nome() +
				" agora possui o saldo de: " + FloatParaStringCom2Casas(RUPay.get_Pessoas(idxUsuarioDeposito).get_saldo()) + "R$\n");
				Sleep(1000);
				break;

			}
				TextoMassa("Voltando ao menu principal...\n");
				Sleep(1000);
				LimpaDeTela();
				break;

			case 6 : // Cadastrar novo usuário
                    RUPay.Cadastrar("Diga se o novo usuário é um:\n"
		"1- Estudante da UnB\n"
		"2- Estudante de baixa renda da UnB\n"
		"3- Outros\n", 
		"Agora, digite o nome do novo usuário: ", 
		"Agora digite a senha do novo usuário: ", 
		"Digite a matrícula do novo usuário (9 dígitos): ",
		"Digite o CPF do novo usuário (11 dígitos): ", 
		fofis);
					continue;
			case 7 : // Ver usuários cadastrados
				RUPay.MostrarTodasAsPessoas();
				if(SairDoMenu())
					break;
			case 8 : // Apagar usuário
				{
					string usuarioApagar;
					int IndiceUsuarioApagar;
					while(true)
					{
						TextoMassa("Escolha o usuário que deseja apagar (Digite o usuário): ");
						getline(cin, usuarioApagar);
						if(usuarioApagar.empty())
						{
							TextoMassa("Usuário não pode ser vazio. Tente novamente!\n");
							continue;
						}
						if (VerificarSaida(usuarioApagar) == -1)
							break;
						if ((usuarioApagar.size() != 9 && usuarioApagar.size() != 11) || !EhDigito(usuarioApagar)) //Verifica se o tamanho do usuário está correto
						{
							TextoMassa("Usuário inválido. Tente novamente!\n");
							continue;
						}
						IndiceUsuarioApagar = RUPay.ValidarCadastro(1, usuarioApagar, 0); //Verifica se o usuário está cadastrado
						if(IndiceUsuarioApagar == -2) //Se não estiver cadastrado, pede o usuário novamente
							{
							IndiceUsuarioApagar = -1; //Reseta o índice
							TextoMassa("Usuário não encontrado. Tente novamente!\n");
							continue;
						}
						RUPay.ApagarPessoa(IndiceUsuarioApagar);
						RUPay.GravarDados(RUPay.get_TodasAsPessoas());
						TextoMassa("Usuário apagado com sucesso!\n");
						Sleep(1000);
						break;
				}
			}
				TextoMassa("Voltando ao menu principal...\n");
				Sleep(1000);
				LimpaDeTela();
				break;
			case 9 : // Sair da conta
				TextoMassa("Saindo da conta...\n");
				Sleep(1000);
				NumeroUsuarioLogado = -1;
				TipoPessoa = 0;
				LimpaDeTela();
				break;
			
			}

	}
	
	if(TipoPessoa == 0)
		continue;
	
	if (TipoPessoa == 2)
	{
	TextoMassa("Bem-vindo ao R.U. Pay, "  + NomeCadastrado + "!" "\nComo podemos ajudar hoje?\n");
	MostrarOpcoesDoMenu2();
	escolha = EscolherMenu(1, 3, false);
	if (escolha == -1)
		continue;
	switch(escolha)
		{
		case 1: //QR code (ainda em desenvolvimento)
			  TextoMassa(QuebraTexto());
              TextoMassa("Gerando seu QR Code...\n");
              Sleep(500);

              ImprimirQRCODE();

			  if(SairDoMenu())
                break;
			case 2: // CARDÁPIO
			{
				TextoMassa("Digite o dia da semana (Segunda a Domingo): ");
				string dia = EscolhaDia();
				string r;
				if (dia == "-1")
					break;
				DiaCardapio* d = RUPay.getCardapio().buscarDia(dia);
				RUPay.getCardapio().mostrarCardapio(d);
				if(SairDoMenu())
					break;
			}
				
		case 3:  //Sair da conta
			TextoMassa("Saindo da conta...\n");
			Sleep(1000);
			NumeroUsuarioLogado = -1;
			LimpaDeTela();
			break;
		default:
			TextoMassa("Opção inválida. Tente novamente.\n");
			Sleep(2000);
			LimpaDeTela();
	}
	}

	// Menu padrão para USUÁRIO COMUM (Tipo 1 ou 3)
	TextoMassa("Bem-vindo ao R.U. Pay, "  + NomeCadastrado + "!" "\nSaldo Atual: " + FloatParaStringCom2Casas(UsuarioAtual.get_saldo()) + "R$" +
    "\nComo podemos ajudar hoje?\n");
	MostrarOpcoesDoMenu();
	escolha = EscolherMenu(1, 6, false);
	if (escolha == -1)
		continue;
	switch(escolha)
		{
		case 1: //Depositar
			TextoMassa(QuebraTexto());
			if(!RUPay.DepositarDinheiro(NumeroUsuarioLogado, "RUpagem no valor de:"))
				break;
			TextoMassa("Depósito realizado com sucesso!\n"
			"Seu saldo atual é: " + FloatParaStringCom2Casas(RUPay.get_Pessoas(NumeroUsuarioLogado).get_saldo()) + "R$"
			"\nVoltando ao menu principal...\n");
			Sleep(2000);
			LimpaDeTela();
			break;
		case 2: //Transferir
			TextoMassa(QuebraTexto());
			if (RUPay.Transferir(NumeroUsuarioLogado) == -1)
			break;
			break;
		case 3: //EXTRATO
			TextoMassa(QuebraTexto());
				{
					string id = UsuarioAtual.get_CPF() != "0" ?
								UsuarioAtual.get_CPF() :
								UsuarioAtual.get_matricula();
					RUPay.VerExtrato(id);
				}
				if(SairDoMenu())
					break;
		case 4: //QR code (ainda em desenvolvimento)
			  TextoMassa(QuebraTexto());
              TextoMassa("Gerando seu QR Code...\n");
              Sleep(500);

              ImprimirQRCODE();

			  if(SairDoMenu())
                break;
			case 5: // CARDÁPIO
			{
				TextoMassa("Digite o dia da semana (Segunda a Domingo): ");
				string dia = EscolhaDia();
				string r;
				if (dia == "-1")
					break;
				DiaCardapio* d = RUPay.getCardapio().buscarDia(dia);
				RUPay.getCardapio().mostrarCardapio(d);
				if(SairDoMenu())
					break;
			}
				
		case 6:  //Sair da conta
			TextoMassa("Saindo da conta...\n");
			Sleep(1000);
			NumeroUsuarioLogado = -1;
			LimpaDeTela();
			break;
		default:
			TextoMassa("Opção inválida. Tente novamente.\n");
			Sleep(2000);
			LimpaDeTela();
	}

	RUPay.GravarDados(RUPay.get_TodasAsPessoas());
	}

	return 0;
}



/*Falta:
1 - Arrumar o TextoMassa (10)
2- Implementar tabela hash para melhorar a busca de usuários
*/