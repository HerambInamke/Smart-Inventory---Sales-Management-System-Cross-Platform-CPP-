import React, { useState, useEffect } from "react";
import { fetchProducts } from "./api";
import ProductTable from "./components/ProductTable";
import AddProductForm from "./components/AddProductForm";
import SaleForm from "./components/SaleForm";

export default function App() {
    const [products, setProducts] = useState([]);

    const loadProducts = async () => {
        const data = await fetchProducts();
        setProducts(Object.values(data));
    };

    useEffect(() => {
        loadProducts();
    }, []);

    return (
        <div style={{ padding: "20px" }}>
            <h1>Smart Inventory System</h1>
            <AddProductForm refresh={loadProducts} />
            <SaleForm refresh={loadProducts} />
            <ProductTable products={products} />
        </div>
    );
}
