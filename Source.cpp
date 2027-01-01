#include<iostream>
#include<pqxx/pqxx>
#include<format>
#include"Windows.h"
#include<vector>

#pragma region 1.функция создания БД
void create_bd(pqxx::connection& c) {
	pqxx::work tx{ c };
	tx.exec("CREATE TABLE IF NOT EXISTS client ("
		"client_id serial primary key, "
		"client_name varchar(50) NOT NULL, "
		"client_lastname varchar(60) NOT NULL, "
		"client_email varchar(60) NOT NULL); ");
	tx.exec("CREATE TABLE IF NOT EXISTS telephone ("
		"client_id integer references client(client_id),"
		"client_telephone varchar(11) NOT NULL);");
	tx.commit();
}
#pragma endregion

#pragma region 2.функция добавления клиента
void insert_client_bd(pqxx::connection& c, std::string name,std::string lastname, std::string email) {
	pqxx::work tx{ c };
	tx.exec(std::format("INSERT INTO client(client_name,client_lastname,client_email)\n"
		"VALUES({},{},{});", tx.quote(name), tx.quote(lastname), tx.quote(email)));
	tx.commit();
}
#pragma endregion

#pragma region 3.функция добавления телефона существующего пользователя

void insert_telephone_bd(pqxx::connection& c,std::vector<std::string> v,std::string id_client) {
	pqxx::work tx{ c };
	std::string sql = std::format("INSERT INTO telephone(client_id, client_telephone) \n"
		"VALUES({}, ",tx.quote(id_client));
	if (v.size() == 1) {
		std::string sql1 = sql + tx.quote(v[0]) + "); ";
		tx.exec(sql1);
	}
	else {
		for (size_t i = 0; i < v.size(); i++) {
			std::string sql2 = sql + tx.quote(v[i]) + "); ";
			tx.exec(sql2);
		}
	}
	tx.commit();
}
#pragma endregion

#pragma region 4.функция изменения данных о клиенте
void alter_client(pqxx::connection& c, std::string name, std::string lastname, std::string email,std::string id_cl) {
	pqxx::work tx{ c };
	tx.exec(std::format("UPDATE client SET client_name = {},client_lastname = {}, "
		"client_email = {} where client_id = {}", tx.quote(name), tx.quote(lastname), tx.quote(email),tx.quote(id_cl)));
	tx.commit();
}
#pragma endregion

#pragma region 5.функция удаления телефона у существующего клиента

void delete_client_telephone(pqxx::connection& c,std::string id_cl, std::vector<std::string> vec) {
	pqxx::work tx{ c };
	std::string tel_number;
	if (vec.size() == 1) {
		tx.exec(std::format("DELETE from telephone where client_id = {} AND client_telephone = {}", tx.quote(id_cl), tx.quote(vec[0])));
	}
	else {
		for (size_t i = 0; i < vec.size(); i++) {
			tx.exec(std::format("DELETE from telephone where client_id = {} AND client_telephone = {}", tx.quote(id_cl), tx.quote(vec[i])));
		}
	}
	tx.commit();
}

#pragma endregion

#pragma region 6.функция удаления существующего клиента

void delete_client(pqxx::connection& c,std::string id_cl, std::vector<std::string> vec) {
	delete_client_telephone(c, id_cl,vec);
	pqxx::work tx{ c };
	tx.exec(std::format("DELETE from client where client_id = {}", tx.quote(id_cl)));
	tx.commit();
}

#pragma endregion

#pragma region 7.функция нахождения клиента по его телефону

void tel_serch(pqxx::connection& c,std::string tel_number) {
	pqxx::work tx{ c };
	pqxx::result res = tx.exec(std::format("SELECT client_id, client_name, client_lastname, client_email from client\n "
		"where client_id IN ("
		"SELECT client_id from telephone\n "
		"where client_telephone={});",tx.quote(tel_number)));
	tx.commit();
	if (res.size() != 0) {
		std::cout << res[0]["client_id"].c_str() << std::endl;
		std::cout << res[0]["client_name"].c_str() << std::endl;
		std::cout << res[0]["client_lastname"].c_str() << std::endl;
		std::cout << res[0]["client_email"].c_str() << std::endl;
	}


}

#pragma endregion

#pragma region 8.функция нахождения клиента по его имени

void name_serch(pqxx::connection& c, std::string cl_name) {
	pqxx::work tx{ c };
	pqxx::result res = tx.exec(std::format("SELECT client_id,client_name,client_lastname,client_email from client \n"
		"where client_name = {}", tx.quote(cl_name)));
	tx.commit();
	if (res.size() != 0) {
		std::cout << res[0]["client_id"].c_str() << std::endl;
		std::cout << res[0]["client_name"].c_str() << std::endl;
		std::cout << res[0]["client_lastname"].c_str() << std::endl;
		std::cout << res[0]["client_email"].c_str() << std::endl;
	}
}

#pragma endregion


#pragma region 9.функция нахождения клиента по его фамилии

void lastname_serch(pqxx::connection& c, std::string cl_lastname) {
	pqxx::work tx{ c };
	pqxx::result res = tx.exec(std::format("SELECT client_id,client_name,client_lastname,client_email from client \n"
		"where client_lastname = {}", tx.quote(cl_lastname)));
	tx.commit();
	if (res.size() != 0) {
		std::cout << res[0]["client_id"].c_str() << std::endl;
		std::cout << res[0]["client_name"].c_str() << std::endl;
		std::cout << res[0]["client_lastname"].c_str() << std::endl;
		std::cout << res[0]["client_email"].c_str() << std::endl;
	}
}
#pragma endregion


#pragma region 10.функция нахождения клиента по его email

void email_serch(pqxx::connection& c, std::string cl_email) {
	pqxx::work tx{ c };
	pqxx::result res = tx.exec(std::format("SELECT client_id,client_name,client_lastname,client_email from client \n"
		"where client_email = {}", tx.quote(cl_email)));
	tx.commit();
	if (res.size() != 0) {
		std::cout << res[0]["client_id"].c_str() << std::endl;
		std::cout << res[0]["client_name"].c_str() << std::endl;
		std::cout << res[0]["client_lastname"].c_str() << std::endl;
		std::cout << res[0]["client_email"].c_str() << std::endl;
	}
}
#pragma endregion

int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	try {
#pragma region подключение
		std::string name{ "Ivan" }, lastname{ "Ivanov" }, email{ "Ivan@gmail.com" };
		pqxx::connection con("host=localhost port=5432 dbname=my_SQL_HOMEWORK1 user=postgres password=****");
#pragma endregion 

#pragma region создание БД
		try {
			create_bd(con);
			std::cout << "Таблица создана" << std::endl;
		}
		catch (...) {
			std::cout << "Ошибка создания таблицы" << std::endl;
		}
#pragma endregion

#pragma region добавление клиента
		try {
			insert_client_bd(con, name, lastname, email);
			std::string name{ "Maks" }, lastname{ "Petrov" }, email{ "MPetrov@gmail.com" };
			insert_client_bd(con, name, lastname, email);
			std::string name1{ "Vlad" }, lastname1{ "Rok" }, email1{ "Anonimus@gmail.com" };
			insert_client_bd(con, name1, lastname1, email1);
			std::string name2{ "Ilon" }, lastname2{ "Mask" }, email2{ "BossSpaseX@gmail.com" };
			insert_client_bd(con, name2, lastname2, email2);
			std::cout << "Клиент успешно добавлен" << std::endl;
		}
		catch (...) {
			std::cout << "Ошибка добавления клиента"<< std::endl;
		}
#pragma endregion

#pragma region добавление телефона существующего клиента
		try {
			std::string id_cl1 = "1";
			std::vector<std::string> vec1{ "89991234567" };
			insert_telephone_bd(con, vec1,id_cl1);
			std::string id_cl2 = "2";
			std::vector<std::string> vec2{ "89997891234", "89997654321"};
			insert_telephone_bd(con, vec2, id_cl2);
			std::string id_cl3 = "3";
			std::vector<std::string> vec3{ "89997777777", "89991561728" };
			insert_telephone_bd(con, vec3, id_cl3);
			std::string id_cl4 = "4";
			std::vector<std::string> vec4{ "89945385270"};
			insert_telephone_bd(con, vec4, id_cl4);
			std::cout << "Телефон успешно добавлен" << std::endl;
		}
		catch (...) {
			std::cout << "Ошибка добавления телефона существующего клиента"<<std::endl;
		}

#pragma endregion

#pragma region изменение данных о клиенте
		try {
			std::string id_cl1 = "1";
			name = "Jon";
			lastname = "Mix";
			email = "Jonmix@gmail.com";
			alter_client(con, name, lastname, email,id_cl1);
			std::cout << "Данные клиента успешно изменены" << std::endl;
		}
		catch (...) {
			std::cout << "Ошибка изменения данных пользователя" << std::endl;
		}
#pragma endregion

#pragma region удаление телефона у существующего клиента
		try {
			std::string id_cl2 = "2";
			std::vector<std::string> vec2{ "89997891234", "89997654321" };
			delete_client_telephone(con, id_cl2,vec2);
			std::cout << "Номер успешно удален" << std::endl;
		}
		catch (...) {
			std::cout << "Ошибка удаления номера существующего клиента" << std::endl;
		}
#pragma endregion

#pragma region удаление существующего клиента
		try {
			std::string id_cl = "3";
			std::vector<std::string> vec3{ "89997777777", "89991561728" };
			delete_client(con, id_cl, vec3);

			std::cout << "Клиент успешно удален" << std::endl;
		}
		catch (...) {
			std::cout << "Ошибка удаления существующего клиента" << std::endl;
		}
#pragma endregion
		
#pragma region поиск клиента по номеру
		try {
			std::string tel_number{"89945385270"};
			std::cout << "____________________" << std::endl;
			tel_serch(con,tel_number);
			std::cout << "____________________" << std::endl;
		}
		catch (...) {
			std::cout << "Ошибка поиска клиента" << std::endl;
		}

#pragma endregion

#pragma region поиск клиента по имени
		try {
			std::string cl_name{ "Jon" };
			std::cout << "____________________" << std::endl;
			name_serch(con, cl_name);
			std::cout << "____________________" << std::endl;
		}
		catch (...) {
			std::cout << "Ошибка поиска клиента" << std::endl;
		}

#pragma endregion

#pragma region поиск клиента по фамилии
		try {
			std::string cl_lastname{ "Petrov" };
			std::cout << "____________________" << std::endl;
			lastname_serch(con, cl_lastname);
			std::cout << "____________________" << std::endl;
		}
		catch (...) {
			std::cout << "Ошибка поиска клиента" << std::endl;
		}

#pragma endregion

#pragma region поиск клиента по email
		try {
			std::string cl_email{ "BossSpaseX@gmail.com" };
			std::cout << "____________________" << std::endl;
			email_serch(con, cl_email);
			std::cout << "____________________" << std::endl;
		}
		catch (...) {
			std::cout << "Ошибка поиска клиента" << std::endl;
		}

#pragma endregion
	} 
	catch (pqxx::sql_error& err) {
		std::cout << "DB not is connection " <<err.what();
		return EXIT_FAILURE;
	}



	return EXIT_SUCCESS;
} 