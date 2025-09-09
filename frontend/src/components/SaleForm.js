import React, { useState } from "react";
import { processSale } from "../api";

export default function SaleForm({ refresh }) {
    const [id, setId] = useState("");
    const [quantity, setQuantity] = useState("");

    const handleSubmit = async (e) => {
        e.preventDefault();
        await processSale(Number(id), Number(quantity));
        setId(""); setQuantity("");
        refresh();
    };

    return (
        <form onSubmit={handleSubmit} style={{ marginBottom: "20px" }}>
            <input placeholder="Product ID" value={id} onChange={e => setId(e.target.value)} />
            <input placeholder="Quantity" value={quantity} onChange={e => setQuantity(e.target.value)} />
            <button type="submit">Process Sale</button>
        </form>
    );
}
