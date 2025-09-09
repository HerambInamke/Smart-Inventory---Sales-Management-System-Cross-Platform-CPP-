import React, { useState } from "react";
import { addProduct } from "../api";

export default function AddProductForm({ refresh }) {
    const [id, setId] = useState("");
    const [name, setName] = useState("");
    const [price, setPrice] = useState("");
    const [quantity, setQuantity] = useState("");

    const handleSubmit = async (e) => {
        e.preventDefault();
        await addProduct({
            id: Number(id),
            name,
            price: Number(price),
            quantity: Number(quantity)
        });
        setId(""); setName(""); setPrice(""); setQuantity("");
        refresh();
    };

    return (
        <form onSubmit={handleSubmit} style={{ marginBottom: "20px" }}>
            <input placeholder="ID" value={id} onChange={e => setId(e.target.value)} />
            <input placeholder="Name" value={name} onChange={e => setName(e.target.value)} />
            <input placeholder="Price" value={price} onChange={e => setPrice(e.target.value)} />
            <input placeholder="Quantity" value={quantity} onChange={e => setQuantity(e.target.value)} />
            <button type="submit">Add Product</button>
        </form>
    );
}
