export type Role = 'admin' | 'operator' | 'field_officer' | 'manager';
export type HazardType = 'pothole' | 'obstacle' | 'waste_tire' | 'damaged_facility';
export type RiskLevel = 'high' | 'medium' | 'low';
export type ReviewStatus = 'pending' | 'approved' | 'rejected';
export type CctvStatus = 'normal' | 'disconnected' | 'degraded';
export type CaseStatus = 'received' | 'in_progress' | 'completed' | 'rejected';
export type DeliveryStatus = 'pending' | 'delivered' | 'failed';

export interface SessionUser {
  id: number;
  email: string;
  name: string;
  role: Role;
  department_id: number | null;
  region_id: number | null;
}

// express-session 타입 보강
declare module 'express-session' {
  interface SessionData {
    user?: SessionUser;
  }
}
