#include "Inventory.h"
#include "Sale.h"
#include "crow_all.h"

int main() {
    Inventory inventory;
    inventory.loadFromFile("data/inventory.txt");

    crow::SimpleApp app;

    // GET all products
    CROW_ROUTE(app, "/products")
    ([&inventory]() {
        auto products = inventory.getAllProducts();
        crow::json::wvalue result;
        int i = 0;
        for(auto &p : products){
            result[i]["id"] = p.getId();
            result[i]["name"] = p.getName();
            result[i]["price"] = p.getPrice();
            result[i]["quantity"] = p.getQuantity();
            i++;
        }
        return result;
    });

    // POST add product
    CROW_ROUTE(app, "/products").methods("POST"_method)
    ([&inventory](const crow::request& req){
        auto x = crow::json::load(req.body);
        if(!x) return crow::response(400, "Invalid JSON");
        try{
            Product p(x["id"].i(), x["name"].s(), x["price"].d(), x["quantity"].i());
            inventory.addProduct(p);
            inventory.saveToFile("data/inventory.txt");
            return crow::response(200, "Product added");
        } catch(std::exception &e) {
            return crow::response(400, e.what());
        }
    });

    // PUT update stock
    CROW_ROUTE(app, "/products/<int>").methods("PUT"_method)
    ([&inventory](const crow::request& req, int id){
        auto x = crow::json::load(req.body);
        if(!x) return crow::response(400, "Invalid JSON");
        try{
            int qty = x["quantity"].i();
            inventory.updateStock(id, qty);
            inventory.saveToFile("data/inventory.txt");
            return crow::response(200, "Stock updated");
        } catch(std::exception &e){
            return crow::response(400, e.what());
        }
    });

    // POST process sale
    CROW_ROUTE(app, "/sales").methods("POST"_method)
    ([&inventory](const crow::request& req){
        auto x = crow::json::load(req.body);
        if(!x) return crow::response(400, "Invalid JSON");
        try{
            int id = x["id"].i();
            int qty = x["quantity"].i();
            Sale::processSale(inventory, id, qty);
            inventory.saveToFile("data/inventory.txt");
            return crow::response(200, "Sale processed");
        } catch(std::exception &e){
            return crow::response(400, e.what());
        }
    });

    app.port(18080).multithreaded().run();
}
